#include <exception>
#include <filesystem>
#include <iostream>

#include <toml++/toml.hpp>
#include <vector>

#include "AppConfig.hpp"
#include "ConfigReader.hpp"
#include "ResultWriter.hpp"
#include "ScanConfig.hpp"
#include "Scanner.hpp"

int main (int argc, char *argv[]) 
{
    std::filesystem::path path;

    //! TODO: Create an argument parser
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

    //! TODO: Make a single entry point and unload the main function
    config::AppConfig appCfg;
    appCfg.input_path = path;
    appCfg.output_path = std::filesystem::current_path() / "result.txt";

    config::ScanConfig scanCfg;
    try
    {
        config::ConfigReader reader;
        scanCfg = reader.load();
    } catch (const std::exception& err) {
        std::cerr << err.what() << '\n';
        return 1;
    }

    try
    {
        std::vector<std::filesystem::path> paths = appCfg.scanner.scan_directory(appCfg.input_path, scanCfg);

        engine::ResultWriter writer;
        writer.write(std::filesystem::current_path() / "result.txt", paths);
    } catch (const std::exception& err) {
        std::cerr << err.what() << '\n';
        return 1;
    }
}
