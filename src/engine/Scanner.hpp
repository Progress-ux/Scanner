#pragma once

#include "config/ScanConfig.hpp"

#include <vector>
#include <filesystem>

namespace engine
{
    /// Scanner for retrieving a list of files from subdirectories
    class Scanner
    {
    public:
        /**
         *  Recursively scans the directory, skipping directories from the blacklist and file extensions not included in the whitelist
         *
         *  The output file is skipped by default and does not enter the final array of paths
         *
         *  @param path Directory path for scanning
         *
         *  @param cfg Config with blacklist information and white file extensions
         *
         *  @return Array of paths to scanned files
         */
        std::vector<std::filesystem::path> scan_directory(
            const std::filesystem::path& path, 
            const std::filesystem::path& output_path,
            const config::ScanConfig& cfg
        );
    };
}
