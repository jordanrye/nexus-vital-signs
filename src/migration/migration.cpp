#include "migration.h"
#include "migration_v1_to_v2.h"
#include "migration_v2_to_v3.h"
#include "migration_v3_to_v4.h"
#include "../shared.h"

namespace Migration
{
    bool MigrateSettingsConfig(json& config, const std::string& fileName)
    {
        if (config.is_null()) return true;

        int version = config.value("schemaVersion", 1);

        if (version > SCHEMA_VERSION)
        {
            std::string message = "Settings file '" + fileName + "' is using an unknown schema version. Attempting to parse file, but some data may be lost.";
            APIDefs->Log(ELogLevel_INFO, "VitalSigns", message.c_str());
        }
        else if (version < SCHEMA_VERSION)
        {
            std::string message = "Settings file '" + fileName + "' is using an older schema version. Migrating to current schema version.";
            APIDefs->Log(ELogLevel_INFO, "VitalSigns", message.c_str());

            if (version < 3) { MigrateSettingsV2ToV3(config); }
        }

        return true;
    }

    bool MigrateLayoutConfig(json& config, const std::string& fileName)
    {
        if (config.is_null()) return true;

        bool isLoaded = false;
        int version = config.value("schemaVersion", 1);

        if (version > SCHEMA_VERSION)
        {
            std::string message = "Layout file '" + fileName + "' is using an unknown schema version. Layout will not be loaded to avoid corruption.";
            APIDefs->Log(ELogLevel_INFO, "VitalSigns", message.c_str());
        }
        else if (version == SCHEMA_VERSION)
        {
            isLoaded = true;
        }
        else if (version < SCHEMA_VERSION)
        {
            std::string message = "Layout file '" + fileName + "' is using an older schema version. Migrating to current schema version.";
            APIDefs->Log(ELogLevel_INFO, "VitalSigns", message.c_str());
            
            if (version < 2) { MigrateLayoutV1ToV2(config); }
            if (version < 3) { MigrateLayoutV2ToV3(config); }
            if (version < 4) { MigrateLayoutV3ToV4(config); }

            config["schemaVersion"] = SCHEMA_VERSION;

            isLoaded = true;
        }

        return isLoaded;
    }

    bool MigratePresetConfig(json& config, const std::string& fileName)
    {
        if (config.is_null()) return true;

        int version = config.value("schemaVersion", 1);

        if (version > SCHEMA_VERSION)
        {
            std::string message = "Presets file '" + fileName + "' is using an unknown schema version. Attempting to parse file, but some data may be lost.";
            APIDefs->Log(ELogLevel_INFO, "VitalSigns", message.c_str());
        }
        else if (version < SCHEMA_VERSION)
        {
            std::string message = "Presets file '" + fileName + "' is using an older schema version. Migrating to current schema version.";
            APIDefs->Log(ELogLevel_INFO, "VitalSigns", message.c_str());
            
            if (version < 2) { MigratePresetV1ToV2(config); }
            if (version < 4) { MigratePresetV3ToV4(config); }
        }

        return true;
    }
}
