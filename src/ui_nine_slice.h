#ifndef VS_UI_NINE_SLICE_H
#define VS_UI_NINE_SLICE_H

#include "nexus/Nexus.h"

#include "addon_types.h"

namespace UI {

    /**
     * Draws a nine-slice border around the inside of a rectangle from `p_min`
     * to `p_max`. The centre of the image is not drawn.
     *
     * @note If the rect is smaller than two corners, every slice is scaled
     * down by the same factor so that the corners meet without overlapping.
     *
     * @return False, having drawn nothing, if the texture has not loaded, so
     * the caller can draw a solid border in its place.
     */
    bool DrawNineSliceBorder(ImDrawList* const drawList, const ImVec2& p_min, const ImVec2& p_max, const NineSlice_t& nineSlice, const Texture& texture);

} // namespace UI

#endif /* VS_UI_NINE_SLICE_H */
