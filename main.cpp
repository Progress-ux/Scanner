#include "Scanner.hpp"
#include <exception>
#include <fstream>
#include <iostream>
#include <filesystem>
#include <string>
#include <unordered_set>
#include <vector>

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

    std::cout << "Current path: " << path << '\n' << '\n';

    std::unordered_set<std::string> blacklist_folders = {
        "build",
        ".cache",
        ".git",
        "pkg"
    };

    std::unordered_set<std::string> whitelist_files = {
        ".hpp",
        ".cpp",
        ".txt"
    };

    engine::Scanner scanner;
    scanner.set_blacklist(blacklist_folders);
    scanner.set_whitelist(whitelist_files);

    std::vector<std::filesystem::path> paths = scanner.recursive_scaner_directory(path);

    std::ofstream file_result {std::filesystem::current_path() / "result.txt"};

    if (!file_result)
    {
        std::cerr << "Cannot open file: " << std::filesystem::current_path() / "result.txt";
        return 1;
    }

    for (const auto& entry : paths)
    {
        try
        {
            file_result << entry << '\n' << '\n';
            std::ifstream read_file(entry);
             
            std::string line;
            while (std::getline(read_file, line))
            {
                file_result << line << '\n';
            }
            file_result << "\n-------------------\n";
        } catch (const std::exception& e) {
            file_result << "\nError to open file: " << entry << '\n';
        }
    }
}
