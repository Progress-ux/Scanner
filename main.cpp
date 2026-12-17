#include <algorithm>
#include <exception>
#include <fstream>
#include <iostream>
#include <filesystem>
#include <string>
#include <vector>

std::vector<std::filesystem::path> scan_directory(
    const std::filesystem::path& path,
    const std::vector<std::string>& whitelist,
    const std::vector<std::string>& blacklist_folder,
    std::vector<std::filesystem::path>& paths
)
{
    for (const auto& entry : std::filesystem::directory_iterator(path))
    {
        try
        {
            if (entry.is_directory())
            {
                bool in_blacklist = false;
                for (const auto& folder : blacklist_folder)
                {
                    if (entry.path().filename() == folder)
                    {
                        in_blacklist = true;
                        break;
                    }
                }
                if (in_blacklist)
                    continue;

                scan_directory(entry.path(), whitelist, blacklist_folder, paths);
            } else if (entry.is_regular_file())
            {
                const auto extension = entry.path().extension().string();

                if (std::find(whitelist.begin(), whitelist.end(), extension)
                        != whitelist.end())
                {
                    paths.push_back(entry.path());
                }
            }
        } catch (const std::filesystem::filesystem_error& e) {
            std::cerr << "Error: " << e.what() << '\n' << '\n';
            continue;
        }
    }
    return paths;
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

    std::cout << "Current path: " << path << '\n' << '\n';

    std::vector<std::string> whitelist = {
        ".hpp",
        ".cpp"
    };

    std::vector<std::string> blacklist_folder = {
        "build",
        ".cache",
        ".git"
    };

    std::vector<std::filesystem::path> paths;
    scan_directory(path, whitelist, blacklist_folder, paths);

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
