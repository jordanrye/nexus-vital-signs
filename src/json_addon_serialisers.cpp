#include "json_addon_serialisers.h"

#include "json_serialisers.h"
#include "json_imgui_serialisers.h"
#include "shared.h"
#include "utilities.h"

void dser_Size_t(json& object, Size_t& size)
{
    if (!object.is_null())
    {
        dser_BasicType(object["width"], size.width);
        dser_BasicType(object["height"], size.height);
    }
}

void dser_Coordinate_t(json& object, Coordinate_t& coordinate)
{
    if (!object.is_null())
    {
        dser_BasicType(object["x"], coordinate.x);
        dser_BasicType(object["y"], coordinate.y);
    }
}

void dser_Position_t(json& object, Position_t& position)
{
    if (!object.is_null())
    {
        dser_BasicType(object["anchor"], position.anchor);
        dser_Coordinate_t(object["offset"], position.offset);
    }
}

void dser_GeneralConfig_t(json& object, GeneralConfig_t& config)
{
    if (!object.is_null())
    {
        dser_BasicType(object["party-layout"], config.partyLayout);
        dser_BasicType(object["party-visibility"], config.partyVisibility);
        dser_BasicType(object["party-hide-self"], config.isHiddenSelfParty);
        
        dser_BasicType(object["raid-layout"], config.raidLayout);
        dser_BasicType(object["raid-visibility"], config.raidVisibility);
        dser_BasicType(object["raid-hide-subgroups"], config.isHiddenSubgroupsRaid);
        dser_BasicType(object["raid-hide-self"], config.isHiddenSelfRaid);
        
        dser_BasicType(object["squad-layout"], config.squadLayout);
        dser_BasicType(object["squad-visibility"], config.squadVisibility);
        dser_BasicType(object["squad-hide-subgroups"], config.isHiddenSubgroupsSquad);
        dser_BasicType(object["squad-hide-self"], config.isHiddenSelfSquad);

        dser_BasicType(object["widget-group-panel-enabled"], config.isEnabledGroupPanelWidget);
        dser_BasicType(object["widget-group-requests-enabled"], config.isEnabledGroupRequestsWidget);

        dser_BasicType(object["native-hide-all"], config.isHiddenNativeAll);
        dser_BasicType(object["native-hide-group-panel"], config.isHiddenNativeGroupPanel);
        dser_BasicType(object["native-hide-group-frames"], config.isHiddenNativeGroupFrames);
        dser_BasicType(object["native-hide-party-frames"], config.isHiddenNativePartyFrames);
        dser_BasicType(object["native-hide-squad-broadcast"], config.isHiddenNativeSquadBroadcast);
        dser_BasicType(object["native-hide-raid-frames"], config.isHiddenNativeRaidFrames);
        dser_BasicType(object["native-hide-squad-frames"], config.isHiddenNativeSquadFrames);
        dser_BasicType(object["native-hide-group-requests"], config.isHiddenNativeGroupRequests);
        dser_BasicType(object["native-hide-squad-info"], config.isHiddenNativeSquadInfo);

        dser_BasicType(object["auto-save-enabled"], config.autoSaveEnabled);
        dser_BasicType(object["menu-width"], config.menuWidth);
    }
}

void dser_Trigger_t(json& object, Trigger_t& trigger)
{
    if (!object.is_null())
    {
        dser_BasicType(object["category"], trigger.category);
        dser_BasicType(object["effect"], trigger.effect);
        dser_BasicType(object["condition"], trigger.condition);
        dser_BasicType(object["threshold"], trigger.threshold);
        dser_BasicType(object["threshold-max"], trigger.thresholdMax);
    }
}

void dser_File_t(json& object, File_t& file)
{
    if (!object.is_null())
    {
        dser_BasicType(object["source"], file.source);
        dser_BasicType(object["path"], file.path);
    }
}

void dser_Icon_t(json& object, Icon_t& icon)
{
    if (!object.is_null())
    {
        dser_File_t(object["file"], icon.file);
        dser_Trigger_t(object["trigger"], icon.trigger);

        /** TODO: Is this needed, or can the UID be moved to IconSingle/IconList? */
        icon.id = g_LayoutEditor.GenerateUID();
    }
}

void dser_TextStyle_t(json& object, TextStyle_t& textStyle)
{
    if (!object.is_null())
    {
        dser_BasicType(object["font-type"], textStyle.fontSource);
        dser_BasicType(object["font"], textStyle.font);
        dser_BasicType(object["font-size-type"], textStyle.fontSizeSource);
        dser_BasicType(object["font-size"], textStyle.fontSize);
        dser_BasicType(object["color-type"], textStyle.colorSource);
        dser_ImColor(object["color"], textStyle.color);
        dser_BasicType(object["decorators-type"], textStyle.decoratorSource);
        dser_BasicType(object["shadow"], textStyle.shadow);
        dser_ImColor(object["shadow-color"], textStyle.shadowColor);
        dser_BasicType(object["outline"], textStyle.outline);
        dser_ImColor(object["outline-color"], textStyle.outlineColor);
    }
}

void dser_Rectangle_t(json& object, Rectangle_t& rectangle)
{
    if (!object.is_null())
    {
        dser_Size_t(object["dimensions"], rectangle.dimensions);
        dser_BasicType(object["rounding"], rectangle.rounding);
        dser_ImColor(object["color"], rectangle.color);
        dser_BasicType(object["border-thickness"], rectangle.borderThickness);
        dser_ImColor(object["border-color"], rectangle.borderColor);
    }
}

void dser_Line_t(json& object, Line_t& line)
{
    if (!object.is_null())
    {
        dser_BasicType(object["style"], line.style);
        dser_BasicType(object["length"], line.length);
        dser_BasicType(object["thickness"], line.thickness);
        dser_ImColor(object["color"], line.color);
    }
}

void dser_Bracket_t(json& object, Bracket_t& bracket)
{
    if (!object.is_null())
    {
        dser_Line_t(object["line"], bracket.line);
        dser_BasicType(object["margin"], bracket.margin);
        dser_BasicType(object["outer-arm-length"], bracket.outerArmLength);
        dser_BasicType(object["inner-arm-length"], bracket.innerArmLength);
        dser_BasicType(object["shadow"], bracket.shadow);
        dser_ImColor(object["shadow-color"], bracket.shadowColor);
        dser_BasicType(object["outline"], bracket.outline);
        dser_ImColor(object["outline-color"], bracket.outlineColor);
    }
}

void dser_IconTextTrigger_t(json& object, IconTextTrigger_t& trigger)
{
    if (!object.is_null())
    {
        dser_BasicType(object["source"], trigger.source);
        dser_BasicType(object["condition"], trigger.condition);
        dser_BasicType(object["threshold"], trigger.threshold);
        dser_BasicType(object["threshold-max"], trigger.thresholdMax);
    }
}

void dser_IconText_t(json& object, IconText_t& iconText)
{
    if (!object.is_null())
    {
        dser_BasicType(object["position-source"], iconText.positionSource);
        dser_Position_t(object["position"], iconText.position);
        dser_TextStyle_t(object["text-style"], iconText.textStyle);
        dser_BasicType(object["text-format-source"], iconText.textFormatSource);
        dser_BasicType(object["text-format-precision"], iconText.textFormatPrecision);
        dser_IconTextTrigger_t(object["trigger"], iconText.trigger);
    }
}

void dser_IconSingle_t(json& object, IconSingle_t& iconSingle)
{
    if (!object.is_null())
    {
        dser_Size_t(object["size"], iconSingle.size);
        dser_Position_t(object["position"], iconSingle.position);
        dser_Icon_t(object["icon"], iconSingle.icon);
        dser_BasicType(object["show-duration"], iconSingle.showDuration);
        dser_IconText_t(object["duration-text"], iconSingle.durationText);
        dser_BasicType(object["show-stacks"], iconSingle.showStacks);
        dser_IconText_t(object["stacks-text"], iconSingle.stacksText);
    }
}

void dser_IconList_t(json& object, IconList_t& iconList)
{
    if (!object.is_null())
    {
        dser_Size_t(object["size"], iconList.size);
        dser_Position_t(object["position"], iconList.position);
        dser_BasicType(object["listLength"], iconList.listLength);
        dser_BasicType(object["listDirection"], iconList.listDirection);
        dser_BasicType(object["listSpacing"], iconList.listSpacing);
        dser_BasicType(object["show-duration"], iconList.showDuration);
        dser_IconText_t(object["duration-text"], iconList.durationText);
        dser_BasicType(object["show-stacks"], iconList.showStacks);
        dser_IconText_t(object["stacks-text"], iconList.stacksText);

        if (!object["list"].is_null() && object["list"].is_array())
        {
            for (auto& icon : object["list"])
            {
                if (!icon.is_null())
                {
                    Icon_t temp{};
                    dser_Icon_t(icon, temp);
                    iconList.list.push_back(temp);
                }
            }
        }
    }
}

void dser_NineSlice_t(json& object, NineSlice_t& nineSlice)
{
    if (!object.is_null())
    {
        dser_File_t(object["file"], nineSlice.file);
        dser_BasicType(object["slice-top"], nineSlice.sliceTop);
        dser_BasicType(object["slice-right"], nineSlice.sliceRight);
        dser_BasicType(object["slice-bottom"], nineSlice.sliceBottom);
        dser_BasicType(object["slice-left"], nineSlice.sliceLeft);
        dser_BasicType(object["scale"], nineSlice.scale);
        dser_BasicType(object["edge-mode"], nineSlice.edgeMode);
        dser_BasicType(object["outset"], nineSlice.outset);
    }
}

void dser_BorderIndicator_t(json& object, BorderIndicator_t& border)
{
    if (!object.is_null())
    {
        dser_ImColor(object["color"], border.color);
        dser_BasicType(object["thickness"], border.thickness);
        dser_Trigger_t(object["trigger"], border.trigger);
    }
}

void dser_ColourIndicator_t(json& object, ColourIndicator_t& colour)
{
    if (!object.is_null())
    {
        dser_ImColor(object["color"], colour.color);
        dser_Trigger_t(object["trigger"], colour.trigger);
    }
}

void dser_GlowIndicator_t(json& object, GlowIndicator_t& glow)
{
    if (!object.is_null())
    {
        dser_ImColor(object["color"], glow.color);
        dser_BasicType(object["position"], glow.position);
        dser_BasicType(object["directionTop"], glow.directionTop);
        dser_BasicType(object["directionBottom"], glow.directionBottom);
        dser_BasicType(object["directionLeft"], glow.directionLeft);
        dser_BasicType(object["directionRight"], glow.directionRight);
        dser_BasicType(object["thicknessType"], glow.thicknessType);
        dser_BasicType(object["thickness"], glow.thickness);
        dser_BasicType(object["hardness"], glow.hardness);
        dser_Trigger_t(object["trigger"], glow.trigger);
    }
}

void dser_TextIndicator_t(json& object, TextIndicator_t& text)
{
    if (!object.is_null())
    {
        dser_Position_t(object["position"], text.position);
        dser_BasicType(object["text-content"], text.textContent);
        dser_BasicType(object["text-custom"], text.textCustom);
        dser_BasicType(object["font-type"], text.fontType);
        dser_BasicType(object["font"], text.font);
        dser_BasicType(object["font-size-type"], text.fontSizeType);
        dser_BasicType(object["font-size"], text.fontSize);
        dser_BasicType(object["color-type"], text.colorType);
        dser_ImColor(object["color"], text.color);
        dser_BasicType(object["decorators-type"], text.decoratorsType);
        dser_BasicType(object["shadow"], text.shadow);
        dser_ImColor(object["shadow-color"], text.shadowColor);
        dser_BasicType(object["outline"], text.outline);
        dser_ImColor(object["outline-color"], text.outlineColor);
        dser_BasicType(object["width-type"], text.widthType);
        dser_BasicType(object["width-value"], text.widthValue);
        dser_Trigger_t(object["trigger"], text.trigger);
    }
}

void dser_BarIndicator_t(json& object, BarIndicator_t& bar)
{
    if (!object.is_null())
    {
        dser_Position_t(object["position"], bar.position);
        dser_Size_t(object["size"], bar.size);
        dser_ImColor(object["background-color"], bar.backgroundColor);
        dser_ImColor(object["foreground-color"], bar.foregroundColor);
        dser_BasicType(object["rounding"], bar.rounding);
        dser_BasicType(object["border-thickness"], bar.borderThickness);
        dser_ImColor(object["border-color"], bar.borderColor);
        dser_BasicType(object["data-source"], bar.dataSource);
        dser_BasicType(object["data-effect"], bar.dataEffect);
        dser_BasicType(object["data-max-value"], bar.dataMaxValue);
        dser_Trigger_t(object["trigger"], bar.trigger);
    }
}

void dser_ThresholdIndicator_t(json& object, ThresholdIndicator_t& threshold)
{
    if (!object.is_null())
    {
        dser_BasicType(object["percentage"], threshold.percentage);
        dser_BasicType(object["stretch-to-fit-height"], threshold.stretchToFitHeight);
        dser_Line_t(object["line"], threshold.line);
        dser_Trigger_t(object["trigger"], threshold.trigger);
    }
}

void dser_PortraitIndicator_t(json& object, PortraitIndicator_t& portrait)
{
    if (!object.is_null())
    {
        dser_Position_t(object["position"], portrait.position);
        dser_Size_t(object["size"], portrait.size);
        dser_BasicType(object["resolution"], portrait.resolution);
        dser_BasicType(object["rounding"], portrait.rounding);
        dser_Trigger_t(object["trigger"], portrait.trigger);
    }
}

void dser_Group_t(json& object, Group_t& group)
{
    if (!object.is_null())
    {
        dser_Trigger_t(object["trigger"], group.trigger);
        dser_BasicType(object["priority-group"], group.priorityGroup);

        if (!object["indicators"].is_null() && object["indicators"].is_array())
        {
            for (auto& indicator_json : object["indicators"])
            {
                if (!indicator_json.is_null())
                {
                    Indicator_t indicator{};
                    dser_Indicator_t(indicator_json, indicator);
                    indicator.id = g_LayoutEditor.GenerateUID();
                    group.indicators.push_back(indicator);
                }
            }
        }
    }
}

void dser_Indicator_t(json& object, Indicator_t& indicator)
{
    if (!object.is_null())
    {
        dser_BasicType(object["enabled"], indicator.enabled);
        dser_BasicType(object["name"], indicator.name);
        dser_BasicType(object["type"], indicator.type);

        if ("Group" == indicator.type) {
            dser_Group_t(object["group"], indicator.group);
        }
        else if ("Icon" == indicator.type) {
            dser_IconSingle_t(object["icon-single"], indicator.iconSingle);
        }
        else if ("Icon List" == indicator.type) {
            dser_IconList_t(object["icon-list"], indicator.iconList);
        }
        else if ("Border" == indicator.type) {
            dser_BorderIndicator_t(object["border"], indicator.border);
        }
        else if ("Colour" == indicator.type) {
            dser_ColourIndicator_t(object["colour"], indicator.colour);
        }
        else if ("Glow" == indicator.type) {
            dser_GlowIndicator_t(object["glow"], indicator.glow);
        }
        else if ("Text" == indicator.type) {
            dser_TextIndicator_t(object["text"], indicator.text);
        }
        else if ("Bar" == indicator.type) {
            dser_BarIndicator_t(object["bar"], indicator.bar);
        }
        else if ("Threshold" == indicator.type) {
            dser_ThresholdIndicator_t(object["threshold"], indicator.threshold);
        }
        else if ("Portrait" == indicator.type) {
            dser_PortraitIndicator_t(object["portrait"], indicator.portrait);
        }
    }
}

void dser_BorderColours_t(json& object, BorderColours_t& colours)
{
    if (!object.is_null())
    {
        dser_ImColor(object["default"], colours.base);
        dser_ImColor(object["hovered"], colours.hovered);
        dser_ImColor(object["selected"], colours.selected);
        dser_ImColor(object["self"], colours.self);
        dser_ImColor(object["commander"], colours.commander);
    }
}

void dser_FrameStatePreset_t(json& object, FrameStatePreset_t& preset)
{
    if (!object.is_null())
    {
        dser_BasicType(object["overlay-enabled"], preset.overlayEnabled);
        dser_ImColor(object["overlay-color"], preset.overlayColor);
        dser_BasicType(object["glow-enabled"], preset.glowEnabled);
        dser_GlowIndicator_t(object["glow"], preset.glow);
    }
}

void dser_StylePreset_t(json& object, StylePreset_t& style)
{
    if (!object.is_null())
    {
        dser_BasicType(object["font-type"], style.fontSource);
        dser_BasicType(object["font"], style.font);
        dser_BasicType(object["font-size"], style.fontSize);

        dser_BasicType(object["colors-type"], style.colorsSource);
        dser_ImColor(object["text-color"], style.text);
        dser_ImColor(object["text-disabled-color"], style.textDisabled);
        dser_ImColor(object["window-background-color"], style.windowBackground);
        dser_ImColor(object["border-color"], style.border);
        dser_ImColor(object["separator-color"], style.separator);
        dser_ImColor(object["frame-background-color"], style.frameBackground);
        dser_ImColor(object["frame-background-hovered-color"], style.frameBackgroundHovered);
        dser_ImColor(object["frame-background-active-color"], style.frameBackgroundActive);
        dser_ImColor(object["button-color"], style.button);
        dser_ImColor(object["button-hovered-color"], style.buttonHovered);
        dser_ImColor(object["button-active-color"], style.buttonActive);
        dser_ImColor(object["check-mark-color"], style.checkMark);
        dser_ImColor(object["selectable-color"], style.selectable);
        dser_ImColor(object["selectable-hovered-color"], style.selectableHovered);
        dser_ImColor(object["selectable-active-color"], style.selectableActive);

        dser_BasicType(object["sizes-type"], style.sizesSource);
        dser_ImVec2(object["window-padding"], style.windowPadding);
        dser_BasicType(object["window-rounding"], style.windowRounding);
        dser_BasicType(object["window-border-size"], style.windowBorderSize);
        dser_ImVec2(object["frame-padding"], style.framePadding);
        dser_BasicType(object["frame-rounding"], style.frameRounding);
        dser_ImVec2(object["item-spacing"], style.itemSpacing);
    }
}

void dser_PlayerFrameProperties_t(json& object, PlayerFrameProperties_t& properties)
{
    if (!object.is_null())
    {
        dser_BasicType(object["shroud-mode"], properties.shroudMode);
        dser_BasicType(object["border-style"], properties.borderStyle);
        dser_NineSlice_t(object["border"], properties.border);
    }
}

void dser_SubgroupHeaderProperties_t(json& object, SubgroupHeaderProperties_t& properties)
{
    if (!object.is_null())
    {
        dser_BasicType(object["visibility"], properties.visibility);
        dser_BasicType(object["position"], properties.position);
        dser_BasicType(object["type"], properties.type);
        dser_BasicType(object["anchor"], properties.anchor);
        dser_BasicType(object["alignment"], properties.alignment);
        dser_BasicType(object["stretch-to-fit-width"], properties.stretchToFitWidth);
        dser_BasicType(object["stretch-to-fit-height"], properties.stretchToFitHeight);
        dser_Coordinate_t(object["offset"], properties.offset);
        dser_BasicType(object["spacing"], properties.spacing);

        dser_Rectangle_t(object["rectangle"], properties.rectangle);
        dser_Line_t(object["line"], properties.line);
        dser_Bracket_t(object["bracket"], properties.bracket);

        dser_TextStyle_t(object["text-style"], properties.textStyle);
        dser_Position_t(object["text-position"], properties.textPosition);
    }
}

void dser_SquadManagerProperties_t(json& object, SquadManagerProperties_t& properties)
{
    if (!object.is_null())
    {
        dser_BasicType(object["allow-drag-drop-without-keybind"], properties.allowDragDropWithoutKeybind);
        dser_BasicType(object["allow-move-without-keybind"], properties.allowMoveWithoutKeybind);
        dser_BasicType(object["allow-resize-without-keybind"], properties.allowResizeWithoutKeybind);
    }
}

void dser_GridProperties_t(json& object, GridProperties_t& properties)
{
    if (!object.is_null())
    {
        dser_BasicType(object["frame-direction"], properties.frameDirection);
        dser_BasicType(object["squad-direction"], properties.squadDirection);
        dser_BasicType(object["max-rows"], properties.maxRows);
        dser_BasicType(object["max-columns"], properties.maxColumns);
        dser_BasicType(object["cell-width"], properties.cellWidth);
        dser_BasicType(object["cell-height"], properties.cellHeight);
        dser_BasicType(object["cell-rounding"], properties.cellRounding);
        dser_BasicType(object["spacing-horizontal"], properties.spacingHorizontal);
        dser_BasicType(object["spacing-vertical"], properties.spacingVertical);
        dser_PlayerFrameProperties_t(object["player-frames"], properties.playerFrames);
        dser_SubgroupHeaderProperties_t(object["subgroup-header"], properties.subgroupHeader);
        dser_SquadManagerProperties_t(object["squad-manager"], properties.squadManager);
    }
}

void dser_RadialProperties_t(json& object, RadialProperties_t& properties)
{
    if (!object.is_null())
    {
        dser_BasicType(object["radius-inner"], properties.sectorRadiusInner);
        dser_BasicType(object["radius-outer"], properties.sectorRadiusOuter);
        dser_BasicType(object["sector-min"], properties.sectorCountMin);
        dser_BasicType(object["sector-max"], properties.sectorCountMax);
        dser_BasicType(object["spacing"], properties.itemSpacing);
    }
}

void dser_Layout_t(json& object, Layout_t& layout)
{
    if (!object.is_null())
    {
        dser_BasicType(object["type"], layout.type);
        dser_BasicType(object["sort-by"], layout.sortBy);
        dser_GridProperties_t(object["grid"], layout.grid);
        dser_RadialProperties_t(object["radial"], layout.radial);
        dser_BasicType(object["border"], layout.itemBorder);
    }
}

json ser_Size_t(const Size_t& size)
{
    json object = json::object();
    object["width"] = size.width;
    object["height"] = size.height;
    return object;
}

json ser_Coordinate_t(const Coordinate_t& coordinate)
{
    json object = json::object();
    object["x"] = coordinate.x;
    object["y"] = coordinate.y;
    return object;
}

json ser_Position_t(const Position_t& position)
{
    json object = json::object();
    object["anchor"] = position.anchor;
    object["offset"] = ser_Coordinate_t(position.offset);
    return object;
}

json ser_GeneralConfig_t(const GeneralConfig_t& config)
{
    json object = json::object();
    object["party-layout"] = config.partyLayout;
    object["party-visibility"] = config.partyVisibility;
    object["party-hide-self"] = config.isHiddenSelfParty;
    
    object["raid-layout"] = config.raidLayout;
    object["raid-visibility"] = config.raidVisibility;
    object["raid-hide-subgroups"] = config.isHiddenSubgroupsRaid;
    object["raid-hide-self"] = config.isHiddenSelfRaid;

    object["squad-layout"] = config.squadLayout;
    object["squad-visibility"] = config.squadVisibility;
    object["squad-hide-subgroups"] = config.isHiddenSubgroupsSquad;
    object["squad-hide-self"] = config.isHiddenSelfSquad;

    object["widget-group-panel-enabled"] = config.isEnabledGroupPanelWidget;
    object["widget-group-requests-enabled"] = config.isEnabledGroupRequestsWidget;
    
    object["native-hide-all"] = config.isHiddenNativeAll;
    object["native-hide-group-panel"] = config.isHiddenNativeGroupPanel;
    object["native-hide-group-frames"] = config.isHiddenNativeGroupFrames;
    object["native-hide-party-frames"] = config.isHiddenNativePartyFrames;
    object["native-hide-squad-broadcast"] = config.isHiddenNativeSquadBroadcast;
    object["native-hide-raid-frames"] = config.isHiddenNativeRaidFrames;
    object["native-hide-squad-frames"] = config.isHiddenNativeSquadFrames;
    object["native-hide-group-requests"] = config.isHiddenNativeGroupRequests;
    object["native-hide-squad-info"] = config.isHiddenNativeSquadInfo;
    
    object["auto-save-enabled"] = config.autoSaveEnabled;
    object["menu-width"] = config.menuWidth;
    return object;
}

json ser_Trigger_t(const Trigger_t& trigger)
{
    json object = json::object();
    object["category"] = trigger.category;
    object["effect"] = trigger.effect;
    object["condition"] = trigger.condition;
    object["threshold"] = trigger.threshold;
    object["threshold-max"] = trigger.thresholdMax;
    return object;
}

json ser_File_t(const File_t& file)
{
    json object = json::object();
    object["source"] = file.source;
    object["path"] = file.path;
    return object;
}

json ser_Icon_t(const Icon_t& icon)
{
    json object = json::object();
    object["file"] = ser_File_t(icon.file);
    object["trigger"] = ser_Trigger_t(icon.trigger);
    return object;
}

json ser_TextStyle_t(const TextStyle_t& textStyle)
{
    json object = json::object();
    object["font-type"] = textStyle.fontSource;
    object["font"] = textStyle.font;
    object["font-size-type"] = textStyle.fontSizeSource;
    object["font-size"] = textStyle.fontSize;
    object["color-type"] = textStyle.colorSource;
    object["color"] = ser_ImColor(textStyle.color);
    object["decorators-type"] = textStyle.decoratorSource;
    object["shadow"] = textStyle.shadow;
    object["shadow-color"] = ser_ImColor(textStyle.shadowColor);
    object["outline"] = textStyle.outline;
    object["outline-color"] = ser_ImColor(textStyle.outlineColor);
    return object;
}

json ser_Rectangle_t(const Rectangle_t& rectangle)
{
    json object = json::object();
    object["dimensions"] = ser_Size_t(rectangle.dimensions);
    object["rounding"] = rectangle.rounding;
    object["color"] = ser_ImColor(rectangle.color);
    object["border-thickness"] = rectangle.borderThickness;
    object["border-color"] = ser_ImColor(rectangle.borderColor);
    return object;
}

json ser_Line_t(const Line_t& line)
{
    json object = json::object();
    object["style"] = line.style;
    object["length"] = line.length;
    object["thickness"] = line.thickness;
    object["color"] = ser_ImColor(line.color);
    return object;
}

json ser_Bracket_t(const Bracket_t& bracket)
{
    json object = json::object();
    object["line"] = ser_Line_t(bracket.line);
    object["margin"] = bracket.margin;
    object["outer-arm-length"] = bracket.outerArmLength;
    object["inner-arm-length"] = bracket.innerArmLength;
    object["shadow"] = bracket.shadow;
    object["shadow-color"] = ser_ImColor(bracket.shadowColor);
    object["outline"] = bracket.outline;
    object["outline-color"] = ser_ImColor(bracket.outlineColor);
    return object;
}

json ser_IconTextTrigger_t(const IconTextTrigger_t& trigger)
{
    json object = json::object();
    object["source"] = trigger.source;
    object["condition"] = trigger.condition;
    object["threshold"] = trigger.threshold;
    object["threshold-max"] = trigger.thresholdMax;
    return object;
}

json ser_IconText_t(const IconText_t& iconText)
{
    json object = json::object();
    object["position-source"] = iconText.positionSource;
    object["position"] = ser_Position_t(iconText.position);
    object["text-style"] = ser_TextStyle_t(iconText.textStyle);
    object["text-format-source"] = iconText.textFormatSource;
    object["text-format-precision"] = iconText.textFormatPrecision;
    object["trigger"] = ser_IconTextTrigger_t(iconText.trigger);
    return object;
}

json ser_IconSingle_t(const IconSingle_t& iconSingle)
{
    json object = json::object();
    object["size"] = ser_Size_t(iconSingle.size);
    object["position"] = ser_Position_t(iconSingle.position);
    object["icon"] = ser_Icon_t(iconSingle.icon);
    object["show-duration"] = iconSingle.showDuration;
    object["duration-text"] = ser_IconText_t(iconSingle.durationText);
    object["show-stacks"] = iconSingle.showStacks;
    object["stacks-text"] = ser_IconText_t(iconSingle.stacksText);
    return object;
}

json ser_IconList_t(const IconList_t& iconList)
{
    json object = json::object();
    object["size"] = ser_Size_t(iconList.size);
    object["position"] = ser_Position_t(iconList.position);
    object["listLength"] = iconList.listLength;
    object["listDirection"] = iconList.listDirection;
    object["listSpacing"] = iconList.listSpacing;
    object["show-duration"] = iconList.showDuration;
    object["duration-text"] = ser_IconText_t(iconList.durationText);
    object["show-stacks"] = iconList.showStacks;
    object["stacks-text"] = ser_IconText_t(iconList.stacksText);

    object["list"] = json::array();
    for (auto& icon : iconList.list)
    {
        object["list"].push_back(ser_Icon_t(icon));
    }

    return object;
}

json ser_NineSlice_t(const NineSlice_t& nineSlice)
{
    json object = json::object();
    object["file"] = ser_File_t(nineSlice.file);
    object["slice-top"] = nineSlice.sliceTop;
    object["slice-right"] = nineSlice.sliceRight;
    object["slice-bottom"] = nineSlice.sliceBottom;
    object["slice-left"] = nineSlice.sliceLeft;
    object["scale"] = nineSlice.scale;
    object["edge-mode"] = nineSlice.edgeMode;
    object["outset"] = nineSlice.outset;
    return object;
}

json ser_BorderIndicator_t(const BorderIndicator_t& border)
{
    json object = json::object();
    object["color"] = ser_ImColor(border.color);
    object["thickness"] = border.thickness;
    object["trigger"] = ser_Trigger_t(border.trigger);
    return object;
}

json ser_ColourIndicator_t(const ColourIndicator_t& colour)
{
    json object = json::object();
    object["color"] = ser_ImColor(colour.color);
    object["trigger"] = ser_Trigger_t(colour.trigger);
    return object;
}

json ser_GlowIndicator_t(const GlowIndicator_t& glow)
{
    json object = json::object();
    object["color"] = ser_ImColor(glow.color);
    object["position"] = glow.position;
    object["directionTop"] = glow.directionTop;
    object["directionBottom"] = glow.directionBottom;
    object["directionLeft"] = glow.directionLeft;
    object["directionRight"] = glow.directionRight;
    object["thicknessType"] = glow.thicknessType;
    object["thickness"] = glow.thickness;
    object["hardness"] = glow.hardness;
    object["trigger"] = ser_Trigger_t(glow.trigger);
    return object;
}

json ser_TextIndicator_t(const TextIndicator_t& text)
{
    json object = json::object();
    object["position"] = ser_Position_t(text.position);
    object["text-content"] = text.textContent;
    object["text-custom"] = text.textCustom;
    object["font-type"] = text.fontType;
    object["font"] = text.font;
    object["font-size-type"] = text.fontSizeType;
    object["font-size"] = text.fontSize;
    object["color-type"] = text.colorType;
    object["color"] = ser_ImColor(text.color);
    object["decorators-type"] = text.decoratorsType;
    object["shadow"] = text.shadow;
    object["shadow-color"] = ser_ImColor(text.shadowColor);
    object["outline"] = text.outline;
    object["outline-color"] = ser_ImColor(text.outlineColor);
    object["width-type"] = text.widthType;
    object["width-value"] = text.widthValue;
    object["trigger"] = ser_Trigger_t(text.trigger);
    return object;
}

json ser_BarIndicator_t(const BarIndicator_t& bar)
{
    json object = json::object();
    object["position"] = ser_Position_t(bar.position);
    object["size"] = ser_Size_t(bar.size);
    object["background-color"] = ser_ImColor(bar.backgroundColor);
    object["foreground-color"] = ser_ImColor(bar.foregroundColor);
    object["rounding"] = bar.rounding;
    object["border-thickness"] = bar.borderThickness;
    object["border-color"] = ser_ImColor(bar.borderColor);
    object["data-source"] = bar.dataSource;
    object["data-effect"] = bar.dataEffect;
    object["data-max-value"] = bar.dataMaxValue;
    object["trigger"] = ser_Trigger_t(bar.trigger);
    return object;
}

json ser_ThresholdIndicator_t(const ThresholdIndicator_t& threshold)
{
    json object = json::object();
    object["percentage"] = threshold.percentage;
    object["stretch-to-fit-height"] = threshold.stretchToFitHeight;
    object["line"] = ser_Line_t(threshold.line);
    object["trigger"] = ser_Trigger_t(threshold.trigger);
    return object;
}

json ser_PortraitIndicator_t(const PortraitIndicator_t& portrait)
{
    json object = json::object();
    object["position"] = ser_Position_t(portrait.position);
    object["size"] = ser_Size_t(portrait.size);
    object["resolution"] = portrait.resolution;
    object["rounding"] = portrait.rounding;
    object["trigger"] = ser_Trigger_t(portrait.trigger);
    return object;
}

json ser_Group_t(const Group_t& group)
{
    json object = json::object();
    object["trigger"] = ser_Trigger_t(group.trigger);
    object["priority-group"] = group.priorityGroup;
    object["indicators"] = json::array();
    for (const auto& indicator : group.indicators)
    {
        object["indicators"].push_back(ser_Indicator_t(indicator));
    }
    return object;
}

json ser_Indicator_t(const Indicator_t& indicator)
{
    json object = json::object();
    object["enabled"] = indicator.enabled;
    object["name"] = indicator.name;
    object["type"] = indicator.type;

    if ("Group" == indicator.type) {
        object["group"] = ser_Group_t(indicator.group);
    }
    else if ("Icon" == indicator.type) {
        object["icon-single"] = ser_IconSingle_t(indicator.iconSingle);
    }
    else if ("Icon List" == indicator.type) {
        object["icon-list"] = ser_IconList_t(indicator.iconList);
    }
    else if ("Border" == indicator.type) {
        object["border"] = ser_BorderIndicator_t(indicator.border);
    }
    else if ("Colour" == indicator.type) {
        object["colour"] = ser_ColourIndicator_t(indicator.colour);
    }
    else if ("Glow" == indicator.type) {
        object["glow"] = ser_GlowIndicator_t(indicator.glow);
    }
    else if ("Text" == indicator.type) {
        object["text"] = ser_TextIndicator_t(indicator.text);
    }
    else if ("Bar" == indicator.type) {
        object["bar"] = ser_BarIndicator_t(indicator.bar);
    }
    else if ("Threshold" == indicator.type) {
        object["threshold"] = ser_ThresholdIndicator_t(indicator.threshold);
    }
    else if ("Portrait" == indicator.type) {
        object["portrait"] = ser_PortraitIndicator_t(indicator.portrait);
    }

    return object;
}

json ser_BorderColours_t(const BorderColours_t& colours)
{
    json object = json::object();
    object["default"] = ser_ImColor(colours.base);
    object["hovered"] = ser_ImColor(colours.hovered);
    object["selected"] = ser_ImColor(colours.selected);
    object["self"] = ser_ImColor(colours.self);
    object["commander"] = ser_ImColor(colours.commander);
    return object;
}

json ser_FrameStatePreset_t(const FrameStatePreset_t& preset)
{
    json object = json::object();
    object["overlay-enabled"] = preset.overlayEnabled;
    object["overlay-color"] = ser_ImColor(preset.overlayColor);
    object["glow-enabled"] = preset.glowEnabled;
    object["glow"] = ser_GlowIndicator_t(preset.glow);
    return object;
}

json ser_StylePreset_t(const StylePreset_t& style)
{
    json object = json::object();
    object["font-type"] = style.fontSource;
    object["font"] = style.font;
    object["font-size"] = style.fontSize;

    object["colors-type"] = style.colorsSource;
    object["text-color"] = ser_ImColor(style.text);
    object["text-disabled-color"] = ser_ImColor(style.textDisabled);
    object["window-background-color"] = ser_ImColor(style.windowBackground);
    object["border-color"] = ser_ImColor(style.border);
    object["separator-color"] = ser_ImColor(style.separator);
    object["frame-background-color"] = ser_ImColor(style.frameBackground);
    object["frame-background-hovered-color"] = ser_ImColor(style.frameBackgroundHovered);
    object["frame-background-active-color"] = ser_ImColor(style.frameBackgroundActive);
    object["button-color"] = ser_ImColor(style.button);
    object["button-hovered-color"] = ser_ImColor(style.buttonHovered);
    object["button-active-color"] = ser_ImColor(style.buttonActive);
    object["check-mark-color"] = ser_ImColor(style.checkMark);
    object["selectable-color"] = ser_ImColor(style.selectable);
    object["selectable-hovered-color"] = ser_ImColor(style.selectableHovered);
    object["selectable-active-color"] = ser_ImColor(style.selectableActive);

    object["sizes-type"] = style.sizesSource;
    object["window-padding"] = ser_ImVec2(style.windowPadding);
    object["window-rounding"] = style.windowRounding;
    object["window-border-size"] = style.windowBorderSize;
    object["frame-padding"] = ser_ImVec2(style.framePadding);
    object["frame-rounding"] = style.frameRounding;
    object["item-spacing"] = ser_ImVec2(style.itemSpacing);
    return object;
}

json ser_PlayerFrameProperties_t(const PlayerFrameProperties_t& properties)
{
    json object = json::object();
    object["shroud-mode"] = properties.shroudMode;
    object["border-style"] = properties.borderStyle;
    object["border"] = ser_NineSlice_t(properties.border);
    return object;
}

json ser_SubgroupHeaderProperties_t(const SubgroupHeaderProperties_t& properties)
{
    json object = json::object();
    object["visibility"] = properties.visibility;
    object["position"] = properties.position;
    object["type"] = properties.type;
    object["anchor"] = properties.anchor;
    object["alignment"] = properties.alignment;
    object["stretch-to-fit-width"] = properties.stretchToFitWidth;
    object["stretch-to-fit-height"] = properties.stretchToFitHeight;
    object["offset"] = ser_Coordinate_t(properties.offset);
    object["spacing"] = properties.spacing;
    
    object["rectangle"] = ser_Rectangle_t(properties.rectangle);
    object["line"] = ser_Line_t(properties.line);
    object["bracket"] = ser_Bracket_t(properties.bracket);
    
    object["text-style"] = ser_TextStyle_t(properties.textStyle);
    object["text-position"] = ser_Position_t(properties.textPosition);
    
    return object;
}

json ser_SquadManagerProperties_t(const SquadManagerProperties_t& properties)
{
    json object = json::object();
    object["allow-drag-drop-without-keybind"] = properties.allowDragDropWithoutKeybind;
    object["allow-move-without-keybind"] = properties.allowMoveWithoutKeybind;
    object["allow-resize-without-keybind"] = properties.allowResizeWithoutKeybind;
    return object;
}

json ser_GridProperties_t(const GridProperties_t& properties)
{
    json object = json::object();
    object["frame-direction"] = properties.frameDirection;
    object["squad-direction"] = properties.squadDirection;
    object["max-rows"] = properties.maxRows;
    object["max-columns"] = properties.maxColumns;
    object["cell-width"] = properties.cellWidth;
    object["cell-height"] = properties.cellHeight;
    object["cell-rounding"] = properties.cellRounding;
    object["spacing-horizontal"] = properties.spacingHorizontal;
    object["spacing-vertical"] = properties.spacingVertical;
    object["player-frames"] = ser_PlayerFrameProperties_t(properties.playerFrames);
    object["subgroup-header"] = ser_SubgroupHeaderProperties_t(properties.subgroupHeader);
    object["squad-manager"] = ser_SquadManagerProperties_t(properties.squadManager);
    return object;
}

json ser_RadialProperties_t(const RadialProperties_t& properties)
{
    json object = json::object();
    object["radius-inner"] = properties.sectorRadiusInner;
    object["radius-outer"] = properties.sectorRadiusOuter;
    object["sector-min"] = properties.sectorCountMin;
    object["sector-max"] = properties.sectorCountMax;
    object["spacing"] = properties.itemSpacing;
    return object;
}

json ser_Layout_t(const Layout_t& layout)
{
    json object = json::object();
    object["type"] = layout.type;
    object["sort-by"] = layout.sortBy;
    object["grid"] = ser_GridProperties_t(layout.grid);
    object["radial"] = ser_RadialProperties_t(layout.radial);
    object["border"] = layout.itemBorder;
    return object;
}
