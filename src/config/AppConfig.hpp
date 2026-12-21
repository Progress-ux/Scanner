#pragma once

#include <filesystem>

namespace config
{
    struct AppConfig
    {
        std::filesystem::path input_path;
        std::filesystem::path output_path;
    };
}
