#include "ui_colorize.h"

#include <Windows.h>
#include <d3d11.h>

#include <cmath>
#include <cstdint>
#include <cstring>
#include <string>

#include "shared.h"

/* Generated at build time by FXC from `shaders/colorize.hlsl`. */
#include "colorize_ps.h"

namespace UI::Colorize {

    /* Matches the shader's constant buffer, which must be a multiple of 16 bytes. */
    struct Params_t
    {
        float hue;        // [0, 1)
        float saturation; // [0, 1]
        float lightness;  // [-1, 1], where `0` keeps the luminance unchanged
        float amount;     // [0, 1], blend from the original to colorized pixel
    };

    enum class State_t
    {
        Uninitialised,
        Ready,
        Failed,
    };

    static State_t state = State_t::Uninitialised;
    static ID3D11Device* device = nullptr;
    static ID3D11DeviceContext* context = nullptr;
    static ID3D11PixelShader* pixelShader = nullptr;
    static ID3D11Buffer* constantBuffer = nullptr;

    /* The pixel shader constant buffer that was bound before ours. ImGui's
     * renderer neither resets nor restores it. */
    static ID3D11Buffer* savedConstantBuffer = nullptr;
    static bool isBound = false;

    template <typename T>
    static void SafeRelease(T*& object)
    {
        if (object != nullptr)
        {
            object->Release();
            object = nullptr;
        }
    }

    static void ReleaseObjects()
    {
        SafeRelease(savedConstantBuffer);
        SafeRelease(constantBuffer);
        SafeRelease(pixelShader);
        SafeRelease(context);
        SafeRelease(device);
        isBound = false;
    }

    static void LogWarning(const std::string& message)
    {
        if (APIDefs != nullptr)
        {
            APIDefs->Log(ELogLevel_WARNING, "VitalSigns", ("Colorize: " + message).c_str());
        }
    }

    /* Creates the shader on first use. If that fails, it is not tried again
     * until Release(). */
    static bool Initialise()
    {
        if (state != State_t::Uninitialised)
        {
            return (state == State_t::Ready);
        }

        state = State_t::Failed;

        if (APIDefs == nullptr || APIDefs->SwapChain == nullptr)
        {
            return false;
        }

        IDXGISwapChain* swapChain = (IDXGISwapChain*)APIDefs->SwapChain;
        if (FAILED(swapChain->GetDevice(__uuidof(ID3D11Device), (void**)&device)))
        {
            LogWarning("Failed to get the DirectX 11 device.");
            ReleaseObjects();
            return false;
        }
        device->GetImmediateContext(&context);

        HRESULT result = device->CreatePixelShader(g_ColorizePixelShader, sizeof(g_ColorizePixelShader), nullptr, &pixelShader);
        if (FAILED(result))
        {
            LogWarning("Failed to create the pixel shader.");
            ReleaseObjects();
            return false;
        }

        D3D11_BUFFER_DESC bufferDesc{};
        bufferDesc.ByteWidth = sizeof(Params_t);
        bufferDesc.Usage = D3D11_USAGE_DYNAMIC;
        bufferDesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
        bufferDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
        if (FAILED(device->CreateBuffer(&bufferDesc, nullptr, &constantBuffer)))
        {
            LogWarning("Failed to create the constant buffer.");
            ReleaseObjects();
            return false;
        }

        state = State_t::Ready;
        return true;
    }

    /* Converts `colour` to HSL from its sRGB values, with the lightness as a
     * shift from 50%. The alpha is the `blend`, packed by `Begin()`. */
    static Params_t MakeParams(ImU32 colour)
    {
        const ImVec4 rgba = ImGui::ColorConvertU32ToFloat4(colour);

        float hue = 0.0f;
        float hsvSaturation = 0.0f;
        float value = 0.0f;
        ImGui::ColorConvertRGBtoHSV(rgba.x, rgba.y, rgba.z, hue, hsvSaturation, value);

        float maxChannel = rgba.x;
        if (rgba.y > maxChannel) { maxChannel = rgba.y; }
        if (rgba.z > maxChannel) { maxChannel = rgba.z; }

        float minChannel = rgba.x;
        if (rgba.y < minChannel) { minChannel = rgba.y; }
        if (rgba.z < minChannel) { minChannel = rgba.z; }

        const float lightness = (maxChannel + minChannel) * 0.5f;
        const float chromaRange = 1.0f - std::fabs(2.0f * lightness - 1.0f);
        const float saturation = (chromaRange > 0.0f) ? ((maxChannel - minChannel) / chromaRange) : 0.0f;

        Params_t params{};
        params.hue = hue;
        params.saturation = saturation;
        params.lightness = 2.0f * lightness - 1.0f;
        params.amount = rgba.w;
        return params;
    }

    /* Runs during Nexus's draw: the colour is packed into the callback data, so
     * nothing has to outlive the frame. */
    static void BindCallback(const ImDrawList* parentList, const ImDrawCmd* cmd)
    {
        (void)parentList;

        if (context == nullptr || isBound)
        {
            return;
        }

        const Params_t params = MakeParams((ImU32)(uintptr_t)cmd->UserCallbackData);

        D3D11_MAPPED_SUBRESOURCE mapped{};
        if (FAILED(context->Map(constantBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &mapped)))
        {
            return;
        }
        memcpy(mapped.pData, &params, sizeof(params));
        context->Unmap(constantBuffer, 0);

        context->PSGetConstantBuffers(0, 1, &savedConstantBuffer);
        context->PSSetConstantBuffers(0, 1, &constantBuffer);
        context->PSSetShader(pixelShader, nullptr, 0);
        isBound = true;
    }

    static void UnbindCallback(const ImDrawList* parentList, const ImDrawCmd* cmd)
    {
        (void)parentList;
        (void)cmd;

        if (context == nullptr || !isBound)
        {
            return;
        }

        context->PSSetConstantBuffers(0, 1, &savedConstantBuffer);
        SafeRelease(savedConstantBuffer);
        isBound = false;
    }

    bool Begin(ImDrawList* const drawList, ImU32 colour, float blend)
    {
        if (!Initialise())
        {
            return false;
        }

        ImColor packedColour(colour);
        packedColour.Value.w = blend;

        drawList->AddCallback(BindCallback, (void*)(uintptr_t)(ImU32)packedColour);
        return true;
    }

    void End(ImDrawList* const drawList)
    {
        drawList->AddCallback(UnbindCallback, nullptr);
        drawList->AddCallback(ImDrawCallback_ResetRenderState, nullptr); // Rebinds ImGui's own pixel shader.
    }

    void Release()
    {
        ReleaseObjects();
        state = State_t::Uninitialised;
    }

} // namespace UI::Colorize
