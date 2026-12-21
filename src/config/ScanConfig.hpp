#pragma once

#include <string>
#include <unordered_set>

namespace config
{
    struct ScanConfig
    {
        std::unordered_set<std::string> blacklist_folders;
        std::unordered_set<std::string> whitelist_files;
    };
}
