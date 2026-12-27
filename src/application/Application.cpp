#include "application/Application.hpp"

#include "cli/Parser.hpp"

#include <exception>
#include <filesystem>
#include <iostream>

#include <vector>

namespace application
{
    int Application::run(int argc, char *argv[])
    {
        try
        {
            appCfg = cli::parse_args(argc, argv);

            config::ScanConfig scanCfg;
            scanCfg = reader.load();

            std::vector<std::filesystem::path> paths = 
                scanner.scan_directory(appCfg.input_path, appCfg.output_path, scanCfg);

            writer.write(appCfg.output_path, paths);
        } catch (const std::exception& err) {
            std::cerr << err.what() << '\n';
            return 1;
        }

        return 0;
    }
}
