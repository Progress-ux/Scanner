#pragma once

#include <string>
#include <unordered_set>

namespace config
{
    struct AppConfig
    {
        std::unordered_set<std::string> blacklist_folders;
        std::unordered_set<std::string> whitelist_files;
    };
}
