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

    static void MigrateIndicatorsV3ToV4(json& indicators)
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

            // Groups contain their own indicators
            if (indicator.contains("group") && indicator["group"].is_object())
            {
                auto& group = indicator["group"];

                if (group.contains("indicators"))
                {
                    MigrateIndicatorsV3ToV4(group["indicators"]);
                }
            }
        }
    }

    void MigrateLayoutV3ToV4(json& config)
    {
        if (config.contains("indicators"))
        {
            MigrateIndicatorsV3ToV4(config["indicators"]);
        }
    }

    void MigratePresetV3ToV4(json& config)
    {
        // Frame state border overrides became the "simple" border colours
        if (!config.is_object())
        {
            return;
        }

        json legacyDefault;
        if (config.contains("colors") && config["colors"].is_object() && config["colors"].contains("border"))
        {
            legacyDefault = config["colors"]["border"];
            config["colors"].erase("border");
        }

        json simple = json::object();
        if (!legacyDefault.is_null())
        {
            simple["default"] = legacyDefault;
        }

        json* frameStates = nullptr;
        if (config.contains("frame-states") && config["frame-states"].is_object())
        {
            frameStates = &config["frame-states"];
        }

        for (const char* state : { "hovered", "selected", "self", "commander" })
        {
            if ((nullptr == frameStates) || !frameStates->contains(state) || !(*frameStates)[state].is_object())
            {
                continue;
            }

            json& preset = (*frameStates)[state];

            // An enabled override keeps its colour; otherwise the state shows the default colour
            const bool isOverride = preset.contains("border-override") && preset["border-override"].is_boolean() && preset["border-override"].get<bool>();
            const bool hasColour = preset.contains("border") && preset["border"].is_object() && preset["border"].contains("color");

            if (isOverride && hasColour)
            {
                simple[state] = preset["border"]["color"];
            }
            else if (!legacyDefault.is_null())
            {
                simple[state] = legacyDefault;
            }

            preset.erase("border-override");
            preset.erase("border");
        }

        // Self and commander are no longer frame states
        if (nullptr != frameStates)
        {
            frameStates->erase("self");
            frameStates->erase("commander");
        }

        if (!config.contains("borders") || !config["borders"].is_object())
        {
            config["borders"] = json::object();
        }

        config["borders"]["simple"] = simple;
    }
}
