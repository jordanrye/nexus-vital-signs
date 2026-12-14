#include "forms.h"

#include "ui_common.h"

/* The preview is drawn no larger than this, and no more than `PREVIEW_MAX_ZOOM`
 * times the image's size. */
static constexpr float PREVIEW_MAX_SIZE = 128.0f;
static constexpr float PREVIEW_MAX_ZOOM = 4.0f;

static const ImU32 PREVIEW_CUT_COLOUR = IM_COL32(255, 0, 255, 200);

/* Shows the image with a line at each cut, so the slices can be lined up with
 * the artwork. */
static void form_NineSlicePreview(const NineSlice_t& nineSlice, const Texture& texture)
{
    const float textureWidth = static_cast<float>(texture.Width);
    const float textureHeight = static_cast<float>(texture.Height);

    const float zoom = ImMin(PREVIEW_MAX_ZOOM, ImMin(PREVIEW_MAX_SIZE / textureWidth, PREVIEW_MAX_SIZE / textureHeight));
    const ImVec2 previewSize(textureWidth * zoom, textureHeight * zoom);

    ImGui::Image(texture.Resource, previewSize);

    const ImVec2 p_min = ImGui::GetItemRectMin();
    const ImVec2 p_max = ImGui::GetItemRectMax();
    ImDrawList* drawList = ImGui::GetWindowDrawList();

    const float cutLeft = p_min.x + (ImClamp(static_cast<float>(nineSlice.sliceLeft), 0.0f, textureWidth) * zoom);
    const float cutRight = p_max.x - (ImClamp(static_cast<float>(nineSlice.sliceRight), 0.0f, textureWidth) * zoom);
    const float cutTop = p_min.y + (ImClamp(static_cast<float>(nineSlice.sliceTop), 0.0f, textureHeight) * zoom);
    const float cutBottom = p_max.y - (ImClamp(static_cast<float>(nineSlice.sliceBottom), 0.0f, textureHeight) * zoom);

    drawList->AddLine(ImVec2(cutLeft, p_min.y), ImVec2(cutLeft, p_max.y), PREVIEW_CUT_COLOUR);
    drawList->AddLine(ImVec2(cutRight, p_min.y), ImVec2(cutRight, p_max.y), PREVIEW_CUT_COLOUR);
    drawList->AddLine(ImVec2(p_min.x, cutTop), ImVec2(p_max.x, cutTop), PREVIEW_CUT_COLOUR);
    drawList->AddLine(ImVec2(p_min.x, cutBottom), ImVec2(p_max.x, cutBottom), PREVIEW_CUT_COLOUR);
    drawList->AddRect(p_min, p_max, ImGui::GetColorU32(ImGuiCol_Border));

    ImGui::SameLine();
    ImGui::TextDisabled("%u x %u px", texture.Width, texture.Height);
}

static void form_NineSliceEdgeMode(std::string& edgeMode)
{
    static const char* edgeModeOptions[] = {
        "Stretch",
        "Repeat",
        "Round"
    };

    int option = 0;
    for (int i = 0; i < IM_ARRAYSIZE(edgeModeOptions); ++i)
    {
        if (edgeMode == edgeModeOptions[i]) { option = i; break; }
    }

    if (ImGui::Combo("Edge Mode##NINE_SLICE_EDGE_MODE", &option, edgeModeOptions, IM_ARRAYSIZE(edgeModeOptions)))
    {
        edgeMode = edgeModeOptions[option];
    }

    ImGui::SameLine();
    ImGui::TextDisabled("(?)");
    ImGui::TooltipGeneric(
        "Defines how the edges fill the space\n" \
        "between the corners.\n" \
        "\n" \
        "Stretch: the edge is stretched to fit.\n" \
        "Repeat: the edge is tiled at its own\n" \
        "  size, and the tiles at each end are\n" \
        "  cut off to fit the frame width.\n" \
        "Round: the edge is tiled a whole number\n" \
        "  of times. Each tile stretches slightly\n" \
        "  to fit the frame width.");
}

static void form_NineSliceSlice(const char* label, int& slice)
{
    if (ImGui::InputInt(label, &slice, 1, 10, ImGuiInputTextFlags_EnterReturnsTrue))
    {
        if (slice < 0)
        {
            slice = 0;
        }
    }
}

void form_NineSlice(NineSlice_t& nineSlice)
{
    ImGui::PushID("NineSlice");
    {
        form_Texture(nineSlice.file);

        const Texture texture = UI::GetOrCreateTexture(nineSlice.file);

        if ((nullptr != texture.Resource) && (texture.Width > 0U) && (texture.Height > 0U))
        {
            form_NineSlicePreview(nineSlice, texture);
        }
        else if (!nineSlice.file.path.empty())
        {
            ImGui::TextDisabled("The image has not loaded.");
        }

        form_NineSliceSlice("Slice (Top)##NINE_SLICE_TOP", nineSlice.sliceTop);
        form_NineSliceSlice("Slice (Right)##NINE_SLICE_RIGHT", nineSlice.sliceRight);
        form_NineSliceSlice("Slice (Bottom)##NINE_SLICE_BOTTOM", nineSlice.sliceBottom);
        form_NineSliceSlice("Slice (Left)##NINE_SLICE_LEFT", nineSlice.sliceLeft);
        ImGui::SameLine();
        ImGui::TextDisabled("(?)");
        ImGui::TooltipGeneric(
            "The distance, in pixels of the image, from\n" \
            "each side of the image to the cut. The\n" \
            "corners are drawn as they are, the edges\n" \
            "fill the space between them, and the\n" \
            "centre is not drawn.");

        if (ImGui::InputFloat("Scale##NINE_SLICE_SCALE", &nineSlice.scale, 0.25f, 1.0f, "%.2f", ImGuiInputTextFlags_EnterReturnsTrue))
        {
            if (nineSlice.scale < 0.25f)
            {
                nineSlice.scale = 0.25f;
            }
        }
        ImGui::SameLine();
        ImGui::TextDisabled("(?)");
        ImGui::TooltipGeneric(
            "The size the border is drawn at. 1.00 draws\n" \
            "one pixel of the image as one pixel on the\n" \
            "screen, and is the sharpest.");

        ImGui::InputInt("Outset##NINE_SLICE_OUTSET", &nineSlice.outset, 1, 10, ImGuiInputTextFlags_EnterReturnsTrue);
        ImGui::SameLine();
        ImGui::TextDisabled("(?)");
        ImGui::TooltipGeneric(
            "How far, in pixels, the frame is moved in\n" \
            "from the edge of the border on every side.\n" \
            "It does not follow Scale. The border keeps the frame's\n" \
            "width and height. Set it to the width of a\n" \
            "transparent margin around the artwork, so\n" \
            "that the frame lines up with the artwork.\n" \
            "Negative values draw the border inside the\n" \
            "frame instead.");

        form_NineSliceEdgeMode(nineSlice.edgeMode);
    }
    ImGui::PopID();
}
