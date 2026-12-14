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
}
