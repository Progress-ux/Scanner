#pragma once

#include "ScanConfig.hpp"

#include <vector>
#include <filesystem>

namespace engine
{
    class Scanner
    {
    public:
        std::vector<std::filesystem::path> 
            scan_directory(const std::filesystem::path& path, const config::ScanConfig& cfg);
    };
}
