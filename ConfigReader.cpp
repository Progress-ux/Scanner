#include "ConfigReader.hpp"
#include "ScanConfig.hpp"
#include <filesystem>
#include <stdexcept>

namespace config
{
    ConfigReader::ConfigReader() 
        : config_path(std::filesystem::current_path() / "config.toml")
    {}

    ScanConfig ConfigReader::load()
    {
        if (!std::filesystem::exists(config_path))
            throw std::runtime_error("Config file not found!");

        try 
        {
            toml::table tbl = toml::parse_file(config_path.string());

            ScanConfig cfg;
            cfg.blacklist_folders = extract_set(tbl, "blacklist_folders");
            cfg.whitelist_files   = extract_set(tbl, "whitelist_files");

            return cfg;
        } catch (const toml::parse_error& err) {
            throw std::runtime_error(
                std::string("Config parse error: ") + std::string(err.description())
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
