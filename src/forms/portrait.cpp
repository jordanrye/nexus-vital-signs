#include "forms.h"

void form_PortraitProperties(Size_t& size, std::string& resolution, int& rounding)
{
    static const char* resolutionOptions[] = {
        "Automatic",
        "32x32",
        "64x64",
        "128x128"
    };

    form_Size(size);

    int resOpt = 0; // Default to "Automatic"
    for (int i = 0; i < IM_ARRAYSIZE(resolutionOptions); ++i)
    {
        if (resolution == resolutionOptions[i]) { resOpt = i; break; }
    }
    if (ImGui::Combo("Resolution##PORTRAIT_RES", &resOpt, resolutionOptions, IM_ARRAYSIZE(resolutionOptions)))
    {
        resolution = resolutionOptions[resOpt];
    }
    ImGui::SameLine();
    ImGui::TextDisabled("(?)");
    ImGui::TooltipGeneric(
        "Resolution at which the game renders a\n" \
        "portrait. The \"Automatic\" option picks\n" \
        "the smallest that covers the dimensions.\n" \
        "\n" \
        "Portraits share a limited space with the\n" \
        "game's own target and party frames, so a\n" \
        "lower resolution leaves room for more\n" \
        "player portraits.");

    ImGui::InputInt("Rounding##PORTRAIT_ROUND", &rounding);
    if (rounding < 0) rounding = 0;
}
