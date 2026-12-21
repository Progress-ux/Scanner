#include "Parser.hpp"

#include "AppConfig.hpp"

#include <stdexcept>

namespace cli 
{
    config::AppConfig parse_args(int argc, char *argv[])
    {
        std::filesystem::path path;

        if (argc > 2)
            throw std::runtime_error("Usage: scanner <path> || scanner (current path)");
        else if (argc == 2)
            path = argv[1];
        else 
            path = std::filesystem::current_path();

        std::error_code ec;
        const bool exists = std::filesystem::exists(path, ec);

        if (ec)
            throw std::runtime_error("Cannot access path '" + path.string() + "': " + ec.message());

        if (!exists)
            throw std::runtime_error("This path does not exist: " + path.string());

        ec.clear();
        const bool is_dir = std::filesystem::is_directory(path, ec);

        if (ec)
            throw std::runtime_error("Cannot check path '" + path.string() + "': " + ec.message());

        if (!is_dir)
            throw std::runtime_error("Specify the path to the folder: " + path.string());

        config::AppConfig cfg;
        cfg.input_path = path;
        cfg.output_path = std::filesystem::current_path() / "result.txt";

        return cfg;
    }
}
