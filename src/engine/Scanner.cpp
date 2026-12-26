#include "Scanner.hpp"

#include <filesystem>

namespace engine
{
    std::vector<std::filesystem::path> Scanner::scan_directory(
        const std::filesystem::path& path, 
        const std::filesystem::path& output_path,
        const config::ScanConfig& cfg
    )
    {
        std::vector<std::filesystem::path> paths;

        auto it = std::filesystem::recursive_directory_iterator(
            path,
            std::filesystem::directory_options::skip_permission_denied
        );

        for (; it != std::filesystem::end(it); ++it)
        {
            const auto& entry = *it;

            if (entry.is_directory())
            {
                if (cfg.blacklist_folders.contains(entry.path().filename().string()))
                    it.disable_recursion_pending();
                continue;
            }

            if (!entry.is_regular_file())
                continue;

            if (entry.path().filename() == output_path.filename())
                continue;

            if (!cfg.whitelist_files.contains(entry.path().extension().string()))
                continue;

            paths.push_back(entry.path());
        }

        return paths;
    }
}
