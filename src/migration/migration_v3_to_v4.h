#ifndef MIGRATION_V3_TO_V4_H
#define MIGRATION_V3_TO_V4_H

#include "nlohmann/json.hpp"

using json = nlohmann::json;

namespace Migration
{
    void MigrateLayoutV3ToV4(json& config);
    void MigratePresetV3ToV4(json& config);
}

#endif // MIGRATION_V3_TO_V4_H
