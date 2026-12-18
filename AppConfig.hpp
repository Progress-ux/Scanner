#pragma once

#include "Scanner.hpp"
#include <filesystem>

namespace config
{
    struct AppConfig
    {
        engine::Scanner scanner;

        std::filesystem::path input_path;
        std::filesystem::path output_path;
    };
}
