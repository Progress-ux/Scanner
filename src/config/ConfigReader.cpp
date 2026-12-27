#include "config/ConfigReader.hpp"
#include "config/ScanConfig.hpp"

#include <cstdlib>
#include <filesystem>
#include <stdexcept>

#include <optional>

namespace
{
    static std::filesystem::path get_home_dir()
    {
#ifdef _WIN32
        if (const char* profile = std::getenv("USERPROFILE");
            profile && *profile)
        {
            return std::filesystem::path(profile);
        }

        const char* drive = std::getenv("HOMEDRIVE");
        const char* path = std::getenv("HOMEPATH");

        if (drive && path)
        {
            return std::filesystem::path(std::string(drive) + path);
        }
#else
        if (const char* home = std::getenv("HOME");
            home && *home)
        {
            return std::filesystem::path(home);
        }
#endif

        return {};
    }

    /**
     * Cross-platform retrieval of the home directory path
     *
     * @return path to config directory
     */
    static std::filesystem::path get_config_dir()
    {
#ifdef _WIN32
        if (const char* appdata = std::getenv("APPDATA");
            appdata && *appdata)
        {
            return std::filesystem::path(appdata) / "scanner";
        }
#else
        if (const char* xdg = std::getenv("XDG_CONFIG_HOME");
            xdg && *xdg)
        {
            const std::filesystem::path config_path(xdg);

            if (config_path.is_absolute())
                return config_path / "scanner";
        }

        const auto home = get_home_dir();

        if (!home.empty())
            return home / ".config" / "scanner";
#endif

        return {};
    }
}

namespace config
{
    ConfigReader::ConfigReader() 
        : config_path(get_config_dir() / "config.toml")
    {}

    ScanConfig ConfigReader::load()
    {
        std::error_code ec;
        const bool exists = std::filesystem::exists(config_path, ec);

        if (ec)
            throw std::runtime_error(
                "Cannot access path '" + config_path.string() + "': " + ec.message()
            );

        if (!exists)
            throw std::runtime_error(
                "Configuration file not found at this path: " +
                config_path.string()
            );

        try 
        {
            toml::table tbl = toml::parse_file(config_path.string());

            ScanConfig cfg;

            auto blacklist_folders = extract_set(tbl, "blacklist_folders");
            if (blacklist_folders.has_value())
                cfg.blacklist_folders = blacklist_folders.value();

            auto whitelist_files = extract_set(tbl, "whitelist_files");
            if (whitelist_files.has_value())
                cfg.whitelist_files = whitelist_files.value();

            return cfg;
        } catch (const toml::parse_error& err) {
            throw std::runtime_error(
                std::string("Config parse error: ") 
                    + std::string(err.description())
            );
        } catch (const std::exception& err) {
            throw std::runtime_error(
                std::string("Config parse error: ") 
                    + std::string(err.what())
            );
        }
    }


    std::optional<std::unordered_set<std::string>>
        ConfigReader::extract_set(const toml::table& tbl, std::string_view key)
    {
        auto node = tbl.get(key);
        if (!node)
            return std::nullopt;

        auto* arr = node->as_array();
        if (!arr)
            throw std::runtime_error("Key '" + std::string(key) + "' is not an array");

        std::unordered_set<std::string> result;
        result.reserve(arr->size());

        for (std::size_t i = 0; i < arr->size(); ++i)
        {
            auto val = (*arr)[i].value<std::string>();
            if (!val)
                throw std::runtime_error("Key '" + std::string(key) + "': element " +
                                  std::to_string(i) + " is not a string");
            result.insert(std::move(*val));
        }

        return result;
    }
}
