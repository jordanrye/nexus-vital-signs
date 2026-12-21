#include "migration_v3_to_v4.h"

namespace Migration
{
    static void MigrateIconV3ToV4(json& icon)
    {
        // An icon's "source" and "path" moved into a nested "file" object
        if (!icon.is_object())
        {
            return;
        }

        json file = json::object();

        if (icon.contains("source"))
        {
            file["source"] = icon["source"];
            icon.erase("source");
        }

        if (icon.contains("path"))
        {
            file["path"] = icon["path"];
            icon.erase("path");
        }

        icon["file"] = file;
    }

    static void MigrateBorderIndicatorV3ToV4(json& border, int itemBorder)
    {
        // A Border indicator gained a style. Its thickness used to always set
        // the width, so one that matches the layout's Border is "Default style"
        // and any other is a "Custom style" Simple border with that thickness.
        if (!border.is_object())
        {
            return;
        }

        int thickness = 1;
        if (border.contains("thickness") && border["thickness"].is_number_integer())
        {
            thickness = border["thickness"].get<int>();
        }

        if (thickness == itemBorder)
        {
            border["style"] = "Default style";
        }
        else
        {
            border["style"] = "Custom style";
            border["custom-style"] = "Simple";
        }

        // Border colours no longer have an alpha, so make them all opaque
        if (border.contains("color") && border["color"].is_array() && (border["color"].size() == 4))
        {
            border["color"][3] = 1.0f;
        }
    }

    static void MigrateIndicatorsV3ToV4(json& indicators, int itemBorder)
    {
        if (!indicators.is_array())
        {
            return;
        }

        for (auto& indicator : indicators)
        {
            if (!indicator.is_object())
            {
                continue;
            }

            if (indicator.contains("icon-single") && indicator["icon-single"].is_object())
            {
                auto& iconSingle = indicator["icon-single"];

                if (iconSingle.contains("icon"))
                {
                    MigrateIconV3ToV4(iconSingle["icon"]);
                }
            }

            if (indicator.contains("icon-list") && indicator["icon-list"].is_object())
            {
                auto& iconList = indicator["icon-list"];

                if (iconList.contains("list") && iconList["list"].is_array())
                {
                    for (auto& icon : iconList["list"])
                    {
                        MigrateIconV3ToV4(icon);
                    }
                }
            }

            if (indicator.contains("border"))
            {
                MigrateBorderIndicatorV3ToV4(indicator["border"], itemBorder);
            }

            // Groups contain their own indicators
            if (indicator.contains("group") && indicator["group"].is_object())
            {
                auto& group = indicator["group"];

                if (group.contains("indicators"))
                {
                    MigrateIndicatorsV3ToV4(group["indicators"], itemBorder);
                }
            }
        }
    }

    static void MoveKey(json& from, const std::string& fromKey, json& to, const std::string& toKey)
    {
        if (from.contains(fromKey))
        {
            to[toKey] = from[fromKey];
            from.erase(fromKey);
        }
    }

    static void MigrateFramePropertiesV3ToV4(json& layout, int itemBorder)
    {
        // The frame's size and rounding moved from "grid" to "player-frames",
        // as did the border thickness from "layout". Radial layouts shared the
        // thickness, but never used it.
        json& grid = layout["grid"];
        if (grid.is_null() || grid.is_object())
        {
            json& playerFrames = grid["player-frames"];
            if (playerFrames.is_null() || playerFrames.is_object())
            {
                MoveKey(grid, "cell-width", playerFrames, "width");
                MoveKey(grid, "cell-height", playerFrames, "height");
                MoveKey(grid, "cell-rounding", playerFrames, "rounding");
                playerFrames["border-thickness"] = itemBorder;
            }
        }

        layout.erase("border");
    }

    void MigrateLayoutV3ToV4(json& config)
    {
        int itemBorder = 1; // The default when a layout does not set it
        if (config.contains("layout") && config["layout"].is_object())
        {
            json& layout = config["layout"];
            if (layout.contains("border") && layout["border"].is_number_integer())
            {
                itemBorder = layout["border"].get<int>();
            }

            MigrateFramePropertiesV3ToV4(layout, itemBorder);
        }

        if (config.contains("indicators"))
        {
            MigrateIndicatorsV3ToV4(config["indicators"], itemBorder);
        }
    }
}
