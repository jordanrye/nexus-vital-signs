#pragma once

#include <string>
#include <vector>

#include "imgui/imgui.h"
#include "imgui/imgui_internal.h"
#include "imgui/misc/cpp/imgui_stdlib.h"
#include "imgui_extensions.h"

#include "shared.h"

void form_BarDataSource(std::string& dataSource, std::string& dataEffect, float& dataMaxValue);
void form_BarProperties(Size_t& size, ImColor& backgroundColor, ImColor& foregroundColor, int& rounding, int& borderThickness, ImColor& borderColor);
void form_Direction(std::string& direction, const std::string label = "Direction");
void form_Font(std::string& fontSource, std::string& fontFilePath);
void form_FontPreset(std::string& fontSource, std::string& fontFilePath);
void form_FontSize(std::string& fontSource, float& fontSize);
void form_FontSizePreset(std::string& fontSource, float& fontSize);
void form_FontColour(std::string& source, ImColor& colour);
void form_FontDecorator(std::string& source, bool& isShadow, ImColor& colourShadow, bool& isOutline, ImColor& colourOutline);
void form_FontDecoratorPreset(bool& isShadow, ImColor& colourShadow, bool& isOutline, ImColor& colourOutline);
void form_IconTextFormatDuration(std::string& source, int& precision, bool showSource = true);
void form_IconTextTriggerDuration(IconTextTrigger_t& trigger, bool showSource = true);
void form_IconTextTriggerStacks(IconTextTrigger_t& trigger, bool showSource = true);
void form_ListLength(std::string& listLength);
void form_ListSpacing(int& listSpacing);
void form_NineSlice(NineSlice_t& nineSlice);
void form_Position(Position_t& position);
void form_Position(std::string& source, Position_t& position);
void form_PortraitProperties(Size_t& size, std::string& resolution, int& rounding);
void form_SelectIndicatorType(std::string& indicatorType, bool isDisabled = false);
void form_SelectLayoutType(std::string& layoutType, bool isDisabled = false);
void form_SelectLayout(const std::vector<std::string>& layouts, std::string& selectedLayout);
void form_Size(Size_t& size);
void form_StyleColorsPreset(StylePreset_t& style);
void form_StyleFontPreset(StylePreset_t& style);
void form_StyleSizesPreset(StylePreset_t& style);
void form_TextDataSource(std::string& textType, std::string& textCustom);
void form_TextLimit(std::string& limitType, float& limitValue);
void form_Texture(Icon_t& icon);
void form_Texture(File_t& file);
void form_Threshold(float& percentage, bool& stretchToFitHeight, Line_t& line);
void form_Trigger(Trigger_t& trigger);
void form_Visibility(std::string& visibility);
