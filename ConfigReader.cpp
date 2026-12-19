#include "ConfigReader.hpp"
#include "ScanConfig.hpp"

#include <cstdlib>
#include <filesystem>
#include <stdexcept>

namespace
{
    /**
     * Cross-platform retrieval of the home directory path
     *
     * @return path to home directory
     */
    static std::filesystem::path get_home_dir()
    {
    #ifdef _WIN32
        if (const char* p = std::getenv("USERPROFILE"))
            return std::filesystem::path(p);

        const char* drive = std::getenv("HOMEDRIVE");
        const char* path = std::getenv("HOMEPATH");
        if (drive && path)
            return std::filesystem::path(std::string(drive) + path);
    #else
        if (const char* p = std::getenv("HOME"))
            return std::filesystem::path(p);
    
    #endif
        return {};
    }
}

namespace config
{
    ConfigReader::ConfigReader() 
        : config_path(get_home_dir() / ".config" / "scanner" / "config.toml")
    {}

    ScanConfig ConfigReader::load()
    {
        if (!std::filesystem::exists(config_path))
            throw std::runtime_error(
                "Configuration file not found at this path: " +
                config_path.string()
            );

        try 
        {
            toml::table tbl = toml::parse_file(config_path.string());

            ScanConfig cfg;
            cfg.blacklist_folders = extract_set(tbl, "blacklist_folders");
            cfg.whitelist_files   = extract_set(tbl, "whitelist_files");

            return cfg;
        } catch (const toml::parse_error& err) {
            throw std::runtime_error(
                std::string("Config parse error: ") 
                    + std::string(err.description())
            );
        }
    }


    std::unordered_set<std::string> 
        ConfigReader::extract_set(const toml::table& tbl, std::string_view key)
    {
        std::unordered_set<std::string> result;
        if (auto* arr = tbl[key].as_array())
            for (auto&& elem : *arr)
                if (auto val = elem.value<std::string>())
                    result.insert(*val);
        return result;
    }
}
