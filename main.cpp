#include <fstream>
#include <iostream>
#include <string>

#include "Scanner.hpp"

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
