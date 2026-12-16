#include "ui_nine_slice.h"

#include <cmath>

#include "imgui/imgui_internal.h"

namespace UI {

    /* Beyond this many tiles an edge is stretched instead, to bound the number 
     * of quads drawn. */
    static constexpr int MAX_TILES_PER_EDGE = 256;

    /* Lengths within this many pixels of each other are treated as equal. */
    static constexpr float LENGTH_TOLERANCE = 0.01f;

    /* One axis of a quad: where it is drawn, and which part of the texture is 
     * drawn there. */
    struct Span_t
    {
        float p0;
        float p1;
        float uv0;
        float uv1;
    };

    /**
     * A span drawn from texture coordinates `uv0` to `uv1`. If it is drawn at
     * a different size to the source, the coordinates are moved half a texel
     * inwards so that the bilinear sampler does not blend in the neighbouring
     * slice (or, at the outside of the image, the opposite side of it).
     */
    static Span_t MakeSpan(float p0, float p1, float uv0, float uv1, float texelUV)
    {
        const float sourceTexels = (uv1 - uv0) / texelUV;
        const bool isScaled = std::fabs((p1 - p0) - sourceTexels) > LENGTH_TOLERANCE;

        if (isScaled)
        {
            uv0 += texelUV * 0.5f;
            uv1 -= texelUV * 0.5f;
        }

        return Span_t{ p0, p1, uv0, uv1 };
    }

    static void AddQuad(ImDrawList* const drawList, ImTextureID texture, ImU32 tint, bool isHorizontal, const Span_t& along, const Span_t& across)
    {
        if ((along.p1 <= along.p0) || (across.p1 <= across.p0))
        {
            return;
        }

        if (isHorizontal)
        {
            drawList->AddImage(texture, ImVec2(along.p0, across.p0), ImVec2(along.p1, across.p1), ImVec2(along.uv0, across.uv0), ImVec2(along.uv1, across.uv1), tint);
        }
        else
        {
            drawList->AddImage(texture, ImVec2(across.p0, along.p0), ImVec2(across.p1, along.p1), ImVec2(across.uv0, along.uv0), ImVec2(across.uv1, along.uv1), tint);
        }
    }

    /**
     * One edge of the border, between two corners.
     *
     * The "along" axis runs between the corners (x for the top and bottom
     * edges, y for the left and right edges), and is filled by the edge mode.
     * The "across" axis is the thickness of the edge, and is always stretched.
     */
    struct Edge_t
    {
        bool isHorizontal;
        float p0;             // Drawn start and end, along the edge.
        float p1;
        float uv0;            // Texture coordinates of the edge slice, along the edge.
        float uv1;
        float texelUV;        // Size of one texel in texture coordinates, along the edge.
        float pixelsPerTexel;
        Span_t across;
    };

    static void DrawEdgeStretched(ImDrawList* const drawList, ImTextureID texture, ImU32 tint, const Edge_t& edge)
    {
        AddQuad(drawList, texture, tint, edge.isHorizontal, MakeSpan(edge.p0, edge.p1, edge.uv0, edge.uv1, edge.texelUV), edge.across);
    }

    /* Whole tiles where each tile is stretched slightly so that a whole number
     * of them fills the edge. */
    static void DrawEdgeRounded(ImDrawList* const drawList, ImTextureID texture, ImU32 tint, const Edge_t& edge, int tileCount)
    {
        const float tileLength = (edge.p1 - edge.p0) / tileCount;

        for (int i = 0; i < tileCount; i++)
        {
            const float tileStart = edge.p0 + (i * tileLength);
            const float tileEnd = (i == (tileCount - 1)) ? edge.p1 : (tileStart + tileLength);

            AddQuad(drawList, texture, tint, edge.isHorizontal, MakeSpan(tileStart, tileEnd, edge.uv0, edge.uv1, edge.texelUV), edge.across);
        }
    }

    /* Tiles at their own size. The whole tiles are centred on the edge, and the
     * tiles at either end are cropped (not scaled) to fit. */
    static void DrawEdgeRepeated(ImDrawList* const drawList, ImTextureID texture, ImU32 tint, const Edge_t& edge, float tileLength)
    {
        const float length = edge.p1 - edge.p0;
        const int wholeTileCount = static_cast<int>(std::floor((length + LENGTH_TOLERANCE) / tileLength));

        /* Start one tile early if there is a cropped tile before the first 
         * whole tile. */
        float firstTileStart = edge.p0 + ((length - (wholeTileCount * tileLength)) * 0.5f);
        if ((firstTileStart - edge.p0) > LENGTH_TOLERANCE)
        {
            firstTileStart -= tileLength;
        }

        for (int i = 0; ; i++)
        {
            const float tileStart = firstTileStart + (i * tileLength);
            const float tileEnd = tileStart + tileLength;

            if (tileStart >= (edge.p1 - LENGTH_TOLERANCE))
            {
                break;
            }

            /* The texture coordinates of the whole tile, then the part of them 
             * inside the edge. */
            const Span_t tile = MakeSpan(tileStart, tileEnd, edge.uv0, edge.uv1, edge.texelUV);

            const float drawnStart = ImMax(tileStart, edge.p0);
            const float drawnEnd = ImMin(tileEnd, edge.p1);
            const float fractionStart = (drawnStart - tileStart) / tileLength;
            const float fractionEnd = (drawnEnd - tileStart) / tileLength;

            const Span_t drawn{
                drawnStart,
                drawnEnd,
                tile.uv0 + ((tile.uv1 - tile.uv0) * fractionStart),
                tile.uv0 + ((tile.uv1 - tile.uv0) * fractionEnd)
            };

            AddQuad(drawList, texture, tint, edge.isHorizontal, drawn, edge.across);
        }
    }

    static void DrawEdge(ImDrawList* const drawList, ImTextureID texture, ImU32 tint, const Edge_t& edge, const std::string& edgeMode)
    {
        const float length = edge.p1 - edge.p0;
        const float sourceTexels = (edge.uv1 - edge.uv0) / edge.texelUV;
        const float tileLength = sourceTexels * edge.pixelsPerTexel;

        if ((length <= 0.0f) || (sourceTexels <= 0.0f) || (edge.across.p1 <= edge.across.p0))
        {
            return;
        }

        /* An edge slice one texel long looks the same in every mode, so it is 
         * drawn as a single quad. */
        const bool isSingleTexel = (sourceTexels <= (1.0f + LENGTH_TOLERANCE));

        if ((edgeMode == "Round") && !isSingleTexel)
        {
            const int tileCount = ImMax(1, static_cast<int>(std::lround(length / tileLength)));

            if (tileCount <= MAX_TILES_PER_EDGE)
            {
                DrawEdgeRounded(drawList, texture, tint, edge, tileCount);
                return;
            }
        }
        else if ((edgeMode == "Repeat") && !isSingleTexel)
        {
            /* The whole tiles, plus a cropped tile at each end. */
            const int tileCount = static_cast<int>(std::ceil(length / tileLength)) + 1;

            if (tileCount <= MAX_TILES_PER_EDGE)
            {
                DrawEdgeRepeated(drawList, texture, tint, edge, tileLength);
                return;
            }
        }

        DrawEdgeStretched(drawList, texture, tint, edge);
    }

    bool DrawNineSliceBorder(ImDrawList* const drawList, const ImVec2& p_min, const ImVec2& p_max, const NineSlice_t& nineSlice, const Texture& texture, ImU32 tint)
    {
        if ((nullptr == texture.Resource) || (0U == texture.Width) || (0U == texture.Height))
        {
            return false;
        }

        if (nineSlice.scale <= 0.0f)
        {
            return true;
        }

        /* Move the rect out by the outset, so that a transparent margin around
         * the artwork can sit outside it. */
        const float outset = static_cast<float>(nineSlice.outset);
        const ImVec2 rect_min(p_min.x - outset, p_min.y - outset);
        const ImVec2 rect_max(p_max.x + outset, p_max.y + outset);

        const float rectWidth = rect_max.x - rect_min.x;
        const float rectHeight = rect_max.y - rect_min.y;

        if ((rectWidth <= 0.0f) || (rectHeight <= 0.0f))
        {
            return true;
        }

        const float textureWidth = static_cast<float>(texture.Width);
        const float textureHeight = static_cast<float>(texture.Height);

        /* Slices in source texels, kept inside the image. */
        float sliceLeft = ImClamp(static_cast<float>(nineSlice.sliceLeft), 0.0f, textureWidth);
        float sliceRight = ImClamp(static_cast<float>(nineSlice.sliceRight), 0.0f, textureWidth);
        float sliceTop = ImClamp(static_cast<float>(nineSlice.sliceTop), 0.0f, textureHeight);
        float sliceBottom = ImClamp(static_cast<float>(nineSlice.sliceBottom), 0.0f, textureHeight);

        if ((sliceLeft + sliceRight) > textureWidth)
        {
            const float fit = textureWidth / (sliceLeft + sliceRight);
            sliceLeft *= fit;
            sliceRight *= fit;
        }

        if ((sliceTop + sliceBottom) > textureHeight)
        {
            const float fit = textureHeight / (sliceTop + sliceBottom);
            sliceTop *= fit;
            sliceBottom *= fit;
        }

        /* Scale down every slice by the same factor if the corners do not fit 
         * in the rect. */
        float pixelsPerTexel = nineSlice.scale;

        if (((sliceLeft + sliceRight) * pixelsPerTexel) > rectWidth)
        {
            pixelsPerTexel = ImMin(pixelsPerTexel, rectWidth / (sliceLeft + sliceRight));
        }

        if (((sliceTop + sliceBottom) * pixelsPerTexel) > rectHeight)
        {
            pixelsPerTexel = ImMin(pixelsPerTexel, rectHeight / (sliceTop + sliceBottom));
        }

        /* Drawn positions of the cuts using whole pixels so that the corners 
         * stay sharp. */
        const float x0 = rect_min.x;
        const float x3 = rect_max.x;
        const float x1 = ImMin(std::round(x0 + (sliceLeft * pixelsPerTexel)), x3);
        const float x2 = ImMax(std::round(x3 - (sliceRight * pixelsPerTexel)), x1);

        const float y0 = rect_min.y;
        const float y3 = rect_max.y;
        const float y1 = ImMin(std::round(y0 + (sliceTop * pixelsPerTexel)), y3);
        const float y2 = ImMax(std::round(y3 - (sliceBottom * pixelsPerTexel)), y1);

        /* Texture coordinates of the cuts. */
        const float u0 = 0.0f;
        const float u1 = sliceLeft / textureWidth;
        const float u2 = (textureWidth - sliceRight) / textureWidth;
        const float u3 = 1.0f;

        const float v0 = 0.0f;
        const float v1 = sliceTop / textureHeight;
        const float v2 = (textureHeight - sliceBottom) / textureHeight;
        const float v3 = 1.0f;

        const float texelU = 1.0f / textureWidth;
        const float texelV = 1.0f / textureHeight;

        ImTextureID textureId = texture.Resource;

        /* Corners */
        AddQuad(drawList, textureId, tint, true, MakeSpan(x0, x1, u0, u1, texelU), MakeSpan(y0, y1, v0, v1, texelV)); // Top-left
        AddQuad(drawList, textureId, tint, true, MakeSpan(x2, x3, u2, u3, texelU), MakeSpan(y0, y1, v0, v1, texelV)); // Top-right
        AddQuad(drawList, textureId, tint, true, MakeSpan(x0, x1, u0, u1, texelU), MakeSpan(y2, y3, v2, v3, texelV)); // Bottom-left
        AddQuad(drawList, textureId, tint, true, MakeSpan(x2, x3, u2, u3, texelU), MakeSpan(y2, y3, v2, v3, texelV)); // Bottom-right

        /* Edges */
        const Edge_t top    { true,  x1, x2, u1, u2, texelU, pixelsPerTexel, MakeSpan(y0, y1, v0, v1, texelV) };
        const Edge_t bottom { true,  x1, x2, u1, u2, texelU, pixelsPerTexel, MakeSpan(y2, y3, v2, v3, texelV) };
        const Edge_t left   { false, y1, y2, v1, v2, texelV, pixelsPerTexel, MakeSpan(x0, x1, u0, u1, texelU) };
        const Edge_t right  { false, y1, y2, v1, v2, texelV, pixelsPerTexel, MakeSpan(x2, x3, u2, u3, texelU) };

        DrawEdge(drawList, textureId, tint, top, nineSlice.edgeMode);
        DrawEdge(drawList, textureId, tint, bottom, nineSlice.edgeMode);
        DrawEdge(drawList, textureId, tint, left, nineSlice.edgeMode);
        DrawEdge(drawList, textureId, tint, right, nineSlice.edgeMode);

        return true;
    }

} // namespace UI
