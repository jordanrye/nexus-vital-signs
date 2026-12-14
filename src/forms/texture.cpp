#include "forms.h"

#include "ui_common.h"

/* Shows the path of a "File" or "URL" source. Unknown sources are shown as "File", as they are drawn. */
static void form_TexturePath(File_t& file)
{
    if (file.source == "URL")
    {
        ImGui::InputText("Filepath##TexFile", &file.path);
    }
    else
    {
        ImGui::ButtonFile("Filepath", file.path, IconsDir.string(), GameDir.string());
    }
}

void form_Texture(Icon_t& icon)
{
    static const char* textureSourceOptions[] {
        "File",
        "URL",
        "Game",
    };

    File_t& file = icon.file;

    const bool hasGameIcon = UI::HasGameIcon(icon.trigger);

    /* The trigger is set above the texture, so a change to one without a game
     * icon falls back to "File" before the source is shown. */
    if ((file.source == "Game") && !hasGameIcon)
    {
        file.source = "File";
        file.path = "";
    }

    /* Unknown sources are shown as "File", as they are drawn. */
    std::string currentSource = "File";
    if (file.source == "URL") currentSource = "URL";
    else if (file.source == "Game") currentSource = "Game";

    // Source
    if (ImGui::BeginCombo("Source##Tex", currentSource.c_str()))
    {
        for (const char* option : textureSourceOptions)
        {
            const bool isSelected = (currentSource == option);
            const bool isUnavailable = (std::string(option) == "Game") && !hasGameIcon;
            const ImGuiSelectableFlags flags = isUnavailable ? ImGuiSelectableFlags_Disabled : ImGuiSelectableFlags_None;

            if (ImGui::Selectable(option, isSelected, flags) && !isSelected)
            {
                file.source = option;
                file.path = "";
            }

            if (isUnavailable && ImGui::IsItemHovered(ImGuiHoveredFlags_AllowWhenDisabled))
            {
                ImGui::SetTooltip("No game icon available for this trigger.");
            }

            if (isSelected)
            {
                ImGui::SetItemDefaultFocus();
            }
        }
        ImGui::EndCombo();
    }

    // Path
    if (currentSource == "Game")
    {
        /* The game icon is found from the trigger. There is no path. */
    }
    else
    {
        form_TexturePath(file);
    }
}

void form_Texture(File_t& file)
{
    static const char* textureSourceOptions[] {
        "File",
        "URL",
    };

    /* Unknown sources are shown as "File", as they are drawn. */
    const std::string currentSource = (file.source == "URL") ? "URL" : "File";

    // Source
    if (ImGui::BeginCombo("Source##Tex", currentSource.c_str()))
    {
        for (const char* option : textureSourceOptions)
        {
            const bool isSelected = (currentSource == option);

            if (ImGui::Selectable(option, isSelected) && !isSelected)
            {
                file.source = option;
                file.path = "";
            }

            if (isSelected)
            {
                ImGui::SetItemDefaultFocus();
            }
        }
        ImGui::EndCombo();
    }

    // Path
    form_TexturePath(file);
}
