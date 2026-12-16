#ifndef JSON_ADDON_SERIALISERS
#define JSON_ADDON_SERIALISERS

#include "nlohmann/json.hpp"

#include "addon_types.h"
#include "layout_types.h"

using json = nlohmann::json;

void dser_Position_t(json& object, Position_t& position);
void dser_Layout_t(json& object, Layout_t& layout);
void dser_GeneralConfig_t(json& object, GeneralConfig_t& config);
void dser_Indicator_t(json& object, Indicator_t& indicator);
void dser_TextStyle_t(json& object, TextStyle_t& textStyle);
void dser_IconText_t(json& object, IconText_t& iconText);
void dser_BorderColours_t(json& object, BorderColours_t& colours);
void dser_FrameStatePreset_t(json& object, FrameStatePreset_t& preset);
void dser_StylePreset_t(json& object, StylePreset_t& style);
void dser_NineSlice_t(json& object, NineSlice_t& nineSlice);

json ser_Position_t(const Position_t& position);
json ser_Layout_t(const Layout_t& position);
json ser_GeneralConfig_t(const GeneralConfig_t& config);
json ser_Indicator_t(const Indicator_t& indicator);
json ser_TextStyle_t(const TextStyle_t& textStyle);
json ser_IconText_t(const IconText_t& iconText);
json ser_BorderColours_t(const BorderColours_t& colours);
json ser_FrameStatePreset_t(const FrameStatePreset_t& preset);
json ser_StylePreset_t(const StylePreset_t& style);
json ser_NineSlice_t(const NineSlice_t& nineSlice);

#endif /* JSON_ADDON_SERIALISERS */