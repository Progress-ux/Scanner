#pragma once

#include <unordered_set>
#include <vector>
#include <filesystem>

namespace engine
{
    class Scanner
    {
    public:
        std::vector<std::filesystem::path> recursive_scaner_directory(const std::filesystem::path& path);

        void add_item_to_blacklist(const std::string& value);
        std::unordered_set<std::string> get_blacklist() const;
        void set_blacklist(const std::unordered_set<std::string>& blacklist_folders);


        void add_item_to_whitelist(const std::string& value);
        void set_whitelist(const std::unordered_set<std::string>& blacklist_folders);
        std::unordered_set<std::string> get_whitelist() const;

    private:
        std::unordered_set<std::string> blacklist_folders;
        std::unordered_set<std::string> whitelist_files;
    };
}
