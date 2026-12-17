#include <filesystem>
#include <fstream>
#include <iostream>
#include <optional>
#include <string>
#include <string_view>
#include <unordered_set>

#include <toml++/toml.hpp>

#include "Scanner.hpp"

struct AppConfig
{
    std::unordered_set<std::string> blacklist_folders;
    std::unordered_set<std::string> whitelist_files;
};

std::unordered_set<std::string> 
    extract_set(const toml::table& tbl, std::string_view key)
{
    std::unordered_set<std::string> result;
    if (auto* arr = tbl[key].as_array())
        for (auto&& elem : *arr)
            if (auto val = elem.value<std::string>())
                result.insert(*val);
    return result;
}

std::optional<AppConfig> 
    parse_config(const std::filesystem::path& config_path)
{
    try 
    {
        toml::table tbl = toml::parse_file(config_path.string());

        AppConfig cfg;
        cfg.blacklist_folders = extract_set(tbl, "blacklist_folders");
        cfg.whitelist_files   = extract_set(tbl, "whitelist_files");

        return cfg;
    } catch (const toml::parse_error& err) {
        std::cerr << "TOML parsing error: " << err << '\n';
        return std::nullopt;
    }
}

int main (int argc, char *argv[]) 
{
    std::filesystem::path path;
    
    if (argc > 2)
    {
        std::cerr << "Usage: scanner <path> || scanner (current path)";
        return 1;
    }
    else if (argc == 2)
        path = argv[1];
    else 
        path = std::filesystem::current_path();

    if (!std::filesystem::exists(path))
    {
        std::cerr << "This path does not exists\n";
        return 1;
    }

    if (!std::filesystem::is_directory(path))
    {
        std::cerr << "Specify the path to the folder\n";
        return 1;
    }

    std::cout << "Current path: " << path << '\n' << '\n';

    std::filesystem::path config_path = 
        std::filesystem::current_path() / "config.toml";

    auto config = parse_config(config_path);
    if (!config.has_value())
        return 1;

    engine::Scanner scanner;
    scanner.set_blacklist(std::move(config->blacklist_folders));
    scanner.set_whitelist(std::move(config->whitelist_files));

    std::vector<std::filesystem::path> paths = scanner.scan_directory(path);

    std::ofstream out {std::filesystem::current_path() / "result.txt"};

    if (!out)
    {
        std::cerr << "Cannot open file: " << std::filesystem::current_path() / "result.txt";
        return 1;
    }

    for (const auto& entry : paths)
    {
        out << entry << '\n' << '\n';
        std::ifstream read_file(entry);

        if (!read_file)
        {
            std::cerr << "Cannot open file: " << entry << '\n';
            continue;
        }
         
        std::string line;
        while (std::getline(read_file, line))
        {
            out << line << '\n';
        }
        out << "\n-------------------\n";
    }
}
