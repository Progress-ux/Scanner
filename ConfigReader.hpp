#pragma once

#include <filesystem>
#include <toml++/toml.hpp>

#include "ScanConfig.hpp"

namespace config
{
    class ConfigReader
    {
    private:
        std::unordered_set<std::string> 
            extract_set(const toml::table& tbl, std::string_view key);
    public:
        /*
         *  @brief Default constructor searches for the configuration file at the following path: current_path() / "config.toml"        
         */
        ConfigReader();

        ScanConfig load();

    private:
        std::filesystem::path config_path;
    };
}
