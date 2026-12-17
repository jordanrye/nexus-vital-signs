/**
 * Colorize pixel shader. 
 *
 * Compiled at build time by FXC (ps_4_0) into `src/colorize_ps.h` as the byte
 * array `g_ColorizePixelShader`. See the FxCompile item in VitalSigns.vcxproj.
 *
 * Input matches output of ImGui's vertex shader (imgui_impl_dx11), and the
 * texture and sampler are the ones the renderer binds per draw. Implementation 
 * based on GIMP's shader pipeline for "Colorize" which works on linear values:
 *
 *  1. The texel is decoded from sRGB to linear.
 *  2. Luminance uses ITU-R 709 weights on the linear values.
 *  3. The HSL result is treated as linear.
 *  4. The blend with the original is done in linear and then encoded to
 *     sRGB, because the render target is not an sRGB format.
 *
 * The colour's HSL values come from its sRGB values (refer to `MakeParams` in
 * `src/ui_colorize.cpp`). It is checked against GIMP's output for a whole
 * border: the mean difference is under 1/255.
 */

cbuffer ColorizeBuffer : register(b0)
{
    float4 params; // hue, saturation, lightness, amount
};

struct PS_INPUT
{
    float4 pos : SV_POSITION;
    float4 col : COLOR0;
    float2 uv  : TEXCOORD0;
};

sampler sampler0;
Texture2D texture0;

float3 HueToRgb(float hue)
{
    float r = abs(hue * 6.0 - 3.0) - 1.0;
    float g = 2.0 - abs(hue * 6.0 - 2.0);
    float b = 2.0 - abs(hue * 6.0 - 4.0);
    return saturate(float3(r, g, b));
}

float3 HslToRgb(float hue, float saturation, float lightness)
{
    float chroma = (1.0 - abs(2.0 * lightness - 1.0)) * saturation;
    return (HueToRgb(hue) - 0.5) * chroma + lightness;
}

float3 SrgbToLinear(float3 srgb)
{
    float3 low = srgb / 12.92;
    float3 high = pow((srgb + 0.055) / 1.055, 2.4);
    return (srgb <= 0.04045) ? low : high;
}

float3 LinearToSrgb(float3 linearRgb)
{
    linearRgb = saturate(linearRgb);
    float3 low = linearRgb * 12.92;
    float3 high = 1.055 * pow(linearRgb, 1.0 / 2.4) - 0.055;
    return (linearRgb <= 0.0031308) ? low : high;
}

float4 main(PS_INPUT input) : SV_Target
{
    float4 texel = texture0.Sample(sampler0, input.uv);
    float3 original = SrgbToLinear(saturate(texel.rgb));
    float luminance = dot(original, float3(0.2126, 0.7152, 0.0722));

    float shift = params.z;
    if (shift > 0.0)
    {
        luminance = luminance * (1.0 - shift) + shift;
    }
    else
    {
        luminance = luminance * (1.0 + shift);
    }

    float3 colorized = HslToRgb(params.x, params.y, luminance);
    float3 blended = lerp(original, saturate(colorized), params.w);
    return float4(LinearToSrgb(blended), texel.a * input.col.a);
}
