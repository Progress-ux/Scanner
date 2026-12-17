#include "Scanner.hpp"

#include <filesystem>
#include <iostream>

namespace engine
{
    std::vector<std::filesystem::path> Scanner::scan_directory(const std::filesystem::path& path)
    {
        std::vector<std::filesystem::path> paths;

        auto it = std::filesystem::recursive_directory_iterator(
            path,
            std::filesystem::directory_options::skip_permission_denied
        );

        for (; it != std::filesystem::end(it); ++it)
        {
            const auto& entry = it;

            if (entry->is_directory())
            {
                if (blacklist_folders.contains(entry->path().filename().string()))
                    it.disable_recursion_pending();
                continue;
            }

            if (!entry->is_regular_file())
                continue;

            if (!whitelist_files.contains(entry->path().extension().string()))
                continue;

            if (entry->path().filename().string() == "result.txt")
                continue;

            paths.push_back(entry->path());
        }

        return paths;
    }

    void Scanner::add_item_to_blacklist(const std::string& value) { blacklist_folders.insert(value); }
    void Scanner::set_blacklist(const std::unordered_set<std::string>& blacklist_folders) { this->blacklist_folders = blacklist_folders; }
    std::unordered_set<std::string> Scanner::get_blacklist() const { return blacklist_folders; }

    void Scanner::add_item_to_whitelist(const std::string& value) { whitelist_files.insert(value); }
    void Scanner::set_whitelist(const std::unordered_set<std::string>& whitelist_files) { this->whitelist_files = whitelist_files; }
    std::unordered_set<std::string> Scanner::get_whitelist() const { return whitelist_files; }
}
