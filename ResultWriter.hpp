#pragma once

#include <filesystem>
#include <vector>

namespace engine
{
    class ResultWriter
    {
    public:
        void write(
            const std::filesystem::path& out_path, 
            const std::vector<std::filesystem::path>& paths
        );
    };
}
