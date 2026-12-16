#ifndef SHARED_TYPES_H
#define SHARED_TYPES_H

#include <string>
#include <vector>

#include "imgui/imgui.h"
#include "layout_types.h"

struct GeneralConfig_t
{
    /* Party (5 Players) */
    std::string partyLayout;
    std::string partyVisibility = "Always show";
    bool isHiddenSelfParty = false;
    std::vector<int> hiddenSubgroupsParty; /** FIXME: To be reimplemented. Session only, not saved. */
    
    /* Raid (10 Players) */
    std::string raidLayout;
    std::string raidVisibility = "Always show";
    bool isHiddenSubgroupsRaid = false;
    bool isHiddenSelfRaid = false;
    std::vector<int> hiddenSubgroupsRaid; /** FIXME: To be reimplemented. Session only, not saved. */

    /* Squad (50 Players) */
    std::string squadLayout;
    std::string squadVisibility = "Always show";
    bool isHiddenSubgroupsSquad = false;
    bool isHiddenSelfSquad = false;
    std::vector<int> hiddenSubgroupsSquad; /** FIXME: To be reimplemented. Session only, not saved. */

    /* Widgets */
    bool isEnabledGroupPanelWidget = true;
    bool isEnabledGroupRequestsWidget = true;

    /* Native Frames */
    bool isHiddenNativeAll = false;
    bool isHiddenNativeGroupPanel = false;
    bool isHiddenNativeGroupFrames = false;
    bool isHiddenNativePartyFrames = false;
    bool isHiddenNativeRaidFrames = false;
    bool isHiddenNativeSquadBroadcast = false;
    bool isHiddenNativeSquadInfo = false;
    bool isHiddenNativeSquadFrames = false;
    bool isHiddenNativeGroupRequests = false;

    /* Editor Settings */
    bool autoSaveEnabled = false;
    float menuWidth = 200.0f;
};

struct ColourPresets_t
{
    /* Default Colours */
    ImColor COLOUR_BACKGROUND = ImColor(0, 0, 0);
    ImColor COLOUR_BACKGROUND_UNKNOWN = ImColor(0, 0, 0, 0);
    ImColor COLOUR_HEALTH = ImColor(74, 133, 62);
    ImColor COLOUR_HEALTH_DOWNED = ImColor(157, 31, 31);
    ImColor COLOUR_HEALTH_DEFEATED = ImColor(78, 15, 15);
    ImColor COLOUR_SHROUD_NECROMANCER = ImColor(38, 70, 45);
    ImColor COLOUR_SHROUD_SPECTER = ImColor(108, 21, 95);
    ImColor COLOUR_BARRIER = ImColor(170, 144, 78, 128);
    ImColor COLOUR_HOVERED = ImColor(255, 255, 255, 32);

    /* Role Colours */
    ImColor COLOUR_ROLE_BACKGROUND = ImColor(0, 0, 0);
    ImColor COLOUR_ROLE_BACKGROUND_UNKNOWN = ImColor(0, 0, 0, 0);
    ImColor COLOUR_ROLE_HEALTH_DAMAGE = ImColor(74, 133, 62);
    ImColor COLOUR_ROLE_HEALTH_DAMAGE_BOON = ImColor(198, 141, 61);
    ImColor COLOUR_ROLE_HEALTH_HEALER_BOON = ImColor(62, 133, 198);
    ImColor COLOUR_ROLE_HEALTH_DOWNED = ImColor(157, 31, 31);
    ImColor COLOUR_ROLE_HEALTH_DEFEATED = ImColor(78, 15, 15);
    ImColor COLOUR_ROLE_SHROUD_NECROMANCER = ImColor(38, 70, 45);
    ImColor COLOUR_ROLE_SHROUD_SPECTER = ImColor(108, 21, 95);
    ImColor COLOUR_ROLE_BARRIER = ImColor(255, 255, 255, 128);
    ImColor COLOUR_ROLE_HOVERED = ImColor(255, 255, 255, 32);

    /* Profession Colours */
    ImColor COLOUR_PROF_BACKGROUND = ImColor(0, 0, 0);
    ImColor COLOUR_PROF_BACKGROUND_UNKNOWN = ImColor(0, 0, 0, 0);
    ImColor COLOUR_PROF_HEALTH_ELEMENTALIST = ImColor(197, 110, 108);
    ImColor COLOUR_PROF_HEALTH_ENGINEER = ImColor(166, 125, 71);
    ImColor COLOUR_PROF_HEALTH_GUARDIAN = ImColor(91, 154, 174);
    ImColor COLOUR_PROF_HEALTH_MESMER = ImColor(146, 97, 170);
    ImColor COLOUR_PROF_HEALTH_NECROMANCER = ImColor(66, 134, 89);
    ImColor COLOUR_PROF_HEALTH_RANGER = ImColor(114, 178, 54);
    ImColor COLOUR_PROF_HEALTH_REVENANT = ImColor(166, 87, 71);
    ImColor COLOUR_PROF_HEALTH_THIEF = ImColor(154, 114, 119);
    ImColor COLOUR_PROF_HEALTH_WARRIOR = ImColor(204, 167, 82);
    ImColor COLOUR_PROF_HEALTH_DOWNED = ImColor(157, 31, 31);
    ImColor COLOUR_PROF_HEALTH_DEFEATED = ImColor(78, 15, 15);
    ImColor COLOUR_PROF_SHROUD_NECROMANCER = ImColor(38, 70, 45);
    ImColor COLOUR_PROF_SHROUD_SPECTER = ImColor(108, 21, 95);
    ImColor COLOUR_PROF_BARRIER = ImColor(255, 255, 255, 128);
    ImColor COLOUR_PROF_HOVERED = ImColor(255, 255, 255, 32);
    
    /* Heat Map Colours */
    ImColor COLOUR_HEATMAP_BACKGROUND = ImColor(0, 0, 0);
    ImColor COLOUR_HEATMAP_BACKGROUND_UNKNOWN = ImColor(0, 0, 0, 0);
    ImColor COLOUR_HEATMAP_HEALTH_100 = ImColor(74, 133, 62);
    ImColor COLOUR_HEATMAP_HEALTH_75 = ImColor(138, 219, 113);
    ImColor COLOUR_HEATMAP_HEALTH_50 = ImColor(219, 172, 113);
    ImColor COLOUR_HEATMAP_HEALTH_25 = ImColor(219, 113, 113);
    ImColor COLOUR_HEATMAP_HEALTH_0 = ImColor(157, 31, 31);
    ImColor COLOUR_HEATMAP_HEALTH_DOWNED = ImColor(157, 31, 31);
    ImColor COLOUR_HEATMAP_HEALTH_DEFEATED = ImColor(78, 15, 15);
    ImColor COLOUR_HEATMAP_SHROUD_NECROMANCER = ImColor(38, 70, 45);
    ImColor COLOUR_HEATMAP_SHROUD_SPECTER = ImColor(108, 21, 95);
    ImColor COLOUR_HEATMAP_BARRIER = ImColor(255, 255, 255, 128);
    ImColor COLOUR_HEATMAP_HOVERED = ImColor(255, 255, 255, 32);

    /** TODO: Party Colours */
    // ImColor COLOUR_PARTY_BACKGROUND = ImColor(0, 0, 0);
    // ImColor COLOUR_PARTY_HEALTH_1 = ImColor(219, 113, 113); /* Red */
    // ImColor COLOUR_PARTY_HEALTH_2 = ImColor(219, 172, 113); /* Yellow */
    // ImColor COLOUR_PARTY_HEALTH_3 = ImColor(138, 219, 113); /* Green */
    // ImColor COLOUR_PARTY_HEALTH_4 = ImColor(113, 219, 191); /* Cyan/Teal */
    // ImColor COLOUR_PARTY_HEALTH_5 = ImColor(113, 149, 219); /* Blue */
    // ImColor COLOUR_PARTY_HEALTH_6 = ImColor(201, 130, 130); /* Dusty Red */
    // ImColor COLOUR_PARTY_HEALTH_7 = ImColor(201, 166, 130); /* Dusty Yellow */
    // ImColor COLOUR_PARTY_HEALTH_8 = ImColor(145, 201, 130); /* Dusty Green */
    // ImColor COLOUR_PARTY_HEALTH_9 = ImColor(130, 201, 183); /* Dusty Cyan */
    // ImColor COLOUR_PARTY_HEALTH_10 = ImColor(130, 151, 201); /* Dusty Blue */
    // ImColor COLOUR_PARTY_HEALTH_11 = ImColor(187, 161, 161); /* Pale Red */
    // ImColor COLOUR_PARTY_HEALTH_12 = ImColor(187, 178, 161); /* Pale Yellow */
    // ImColor COLOUR_PARTY_HEALTH_13 = ImColor(166, 187, 161); /* Pale Green */
    // ImColor COLOUR_PARTY_HEALTH_14 = ImColor(161, 187, 180); /* Pale Cyan */
    // ImColor COLOUR_PARTY_HEALTH_15 = ImColor(161, 168, 187); /* Pale Blue */
    // ImColor COLOUR_PARTY_BARRIER = ImColor(255, 255, 255, 128);
    // ImColor COLOUR_PARTY_HOVERED = ImColor(255, 255, 255, 32);

    /** TODO: Move into separate `Indicator` config. */
    ImColor COLOUR_BOONS_1 = ImColor(198, 128, 28);
    ImColor COLOUR_BOONS_2 = ImColor(188, 118, 18);
    ImColor COLOUR_CONDITIONS_1 = ImColor(146, 32, 32);
    ImColor COLOUR_CONDITIONS_2 = ImColor(132, 32, 32);
};

/**
 * The border colour of a frame in each state. When a frame is in more than
 * one state, the first of Self, Commander, Selected and Hovered is used. A
 * Border indicator takes precedence over all of them.
 */
struct BorderColours_t
{
    ImColor base;
    ImColor hovered;
    ImColor selected;
    ImColor self;
    ImColor commander;
};

struct BorderPresets_t
{
    /* Solid borders. */
    BorderColours_t simple;

    /* Tints for textured borders: white draws the image unchanged. */
    BorderColours_t textured;

    BorderPresets_t()
    {
        simple.base = ImColor(0, 0, 0);
        simple.hovered = ImColor(0, 0, 0);
        simple.selected = ImColor(0, 0, 0);
        simple.self = ImColor(255, 255, 255);
        simple.commander = ImColor(255, 255, 255);

        textured.base = ImColor(255, 255, 255);
        textured.hovered = ImColor(255, 255, 255);
        textured.selected = ImColor(255, 255, 255);
        textured.self = ImColor(255, 255, 255);
        textured.commander = ImColor(255, 255, 255);
    }
};

struct FrameStatePreset_t
{
    bool overlayEnabled = false;
    ImColor overlayColor = ImColor(255, 255, 255, 32);

    bool glowEnabled = false;
    GlowIndicator_t glow;
};

struct FrameStatePresets_t
{
    FrameStatePreset_t hovered;
    FrameStatePreset_t selected;

    FrameStatePresets_t()
    {
        // Hovered
        hovered.overlayEnabled = true;
        hovered.overlayColor = ImColor(255, 255, 255, 32);

        // Selected
        selected.glowEnabled = true;
        selected.glow.color = ImColor(34, 153, 238, 255);
        selected.glow.position = "Inner";
        selected.glow.directionTop = false;
        selected.glow.directionBottom = false;
        selected.glow.directionLeft = true;
        selected.glow.directionRight = false;
        selected.glow.thicknessType = "Percentage";
        selected.glow.thickness = 50.0f;
        selected.glow.hardness = 0.0f;
    }
};

struct StylePreset_t
{
    /* Font, an empty file path keeps the Nexus font at the custom size */
    std::string fontSource = "Nexus font";
    std::string font;
    float fontSize = 0.0f;

    /* Colors */
    std::string colorsSource = "Nexus colors";
    ImColor text;
    ImColor textDisabled;
    ImColor windowBackground;
    ImColor border;
    ImColor separator;
    ImColor frameBackground;
    ImColor frameBackgroundHovered;
    ImColor frameBackgroundActive;
    ImColor button;
    ImColor buttonHovered;
    ImColor buttonActive;
    ImColor checkMark;
    ImColor selectable;
    ImColor selectableHovered;
    ImColor selectableActive;

    /* Sizes */
    std::string sizesSource = "Nexus sizes";
    ImVec2 windowPadding = ImVec2(0.0f, 0.0f);
    float windowRounding = 0.0f;
    float windowBorderSize = 0.0f;
    ImVec2 framePadding = ImVec2(0.0f, 0.0f);
    float frameRounding = 0.0f;
    ImVec2 itemSpacing = ImVec2(0.0f, 0.0f);
};

struct StylePresets_t
{
    StylePreset_t groupPanel;
    StylePreset_t groupRequests;
};

#endif /* SHARED_TYPES_H */
