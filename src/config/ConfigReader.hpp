#pragma once

#include <filesystem>
#include <toml++/toml.hpp>

#include <optional>

#include "ScanConfig.hpp"

#include <optional>
#include <unordered_set>


namespace config
{
    /// Cross-platform reader config
    class ConfigReader
    {
    private:
        /**
         * Extracting directories from the blacklist and file extensions from the whitelist
         *
         * @param tbl Loaded toml table
         *
         * @param key Suitable key from the config
         *
         * @return Array strings on key
         */
        std::optional<std::unordered_set<std::string>>
            extract_set(const toml::table& tbl, std::string_view key);
    public:
        /**
         *  Default constructor searches for the configuration file at the following path: home_dir() / ".config" / "scanner" / "config.toml"        
         */
        ConfigReader();


        /**
         *  Parsing configuration file
         *
         *  @return ScanConfig information
         *
         *  @throws std::runtime_error if the TOML configuration is opened incorrectly or config.toml not found
         */
        ScanConfig load();

    private:
        std::filesystem::path config_path;
    };
}
