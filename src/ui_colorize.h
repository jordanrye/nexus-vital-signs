#ifndef VS_UI_COLORIZE_H
#define VS_UI_COLORIZE_H

#include "imgui/imgui.h"

namespace UI::Colorize {

    /**
     * @brief Colorizes any images added to `drawList` until `End()` is called.
     *
     * @note Implementation is based on GIMP's Colorize filter: each pixel's 
     * luminance is mapped to one hue and saturation, with a lightness shift.
     * All three come from from `colour` converted to HSL, so a colour of 50% 
     * lightness keeps the image's own shading, darker colours darken it, and 
     * lighter colours lighten it.
     *
     * @param[inout] drawList The draw list the images are added to. A callback
     * that binds the colorize shader is appended to it.
     * @param[in] colour The colorize colour. Its alpha is ignored.
     * @param[in] blend How much of the colorized pixel to use, from 0 (the
     * original image) to 1 (fully colorized).
     *
     * @return True if successfully begun.
     */
    bool Begin(ImDrawList* const drawList, ImU32 colour, float blend);

    /**
     * @brief Restores ImGui's default rendering after `Begin()`.
     *
     * @param[inout] drawList The draw list passed to `Begin()`. Callbacks that
     * unbind the colorize shader and reset ImGui's render state are appended.
     */
    void End(ImDrawList* const drawList);

    /**
     * @brief Releases the shader and its DirectX objects. This function should
     * be called when the addon unloads.
     */
    void Release();

} // namespace UI::Colorize

#endif /* VS_UI_COLORIZE_H */
