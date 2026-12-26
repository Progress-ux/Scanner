#include "Parser.hpp"

#include "AppConfig.hpp"

#include <filesystem>
#include <stdexcept>

#include <argparse/argparse.hpp>

namespace
{
    void validate_input_path(const std::filesystem::path& input_path)
    {
        std::error_code ec;
        const auto path_status = std::filesystem::status(input_path, ec);

        if (ec && ec != std::errc::no_such_file_or_directory)
            throw std::runtime_error(
                "Failed to get path status: " +
                input_path.string() + ": " + ec.message()
            );

        if (ec)
            throw std::runtime_error(
                "Failed to get path status: " +
                input_path.string() + ": " + ec.message()
            );

        if (!std::filesystem::exists(path_status))
            throw std::runtime_error(
                "Path does not exist: " + input_path.string()
            );

        if (!std::filesystem::is_directory(path_status))
            throw std::runtime_error(
                "Path is not a directory: " + input_path.string()
            );

    }

    void validate_output_path(const std::filesystem::path& output_path)
    {
        if (output_path.extension().string() != ".txt")
            throw std::runtime_error(
                "Output file must have a '.txt' extension, got: " + 
                output_path.extension().string()
            );

        std::error_code ec;
        const auto output_status = std::filesystem::status(output_path, ec);

        if (ec && ec != std::errc::no_such_file_or_directory)
            throw std::runtime_error(
                "Failed to get output file status: " +
                output_path.string() + ": " + ec.message()
            );

        if (std::filesystem::exists(output_status) &&
            !std::filesystem::is_regular_file(output_status))
            throw std::runtime_error(
                "Output path is not a regular file: " + output_path.string()
            );

        const auto parent = output_path.parent_path();

        if (!parent.empty())
        {
            const bool is_directory = 
                std::filesystem::is_directory(parent, ec);

            if (ec)
                throw std::runtime_error(
                    "Failed to check if output file parent directory exists: " + 
                    parent.string() + ": " + ec.message()
                );

            if (!is_directory)
                throw std::runtime_error(
                    "Output file parent directory is not a directory: " + 
                    parent.string()
                );

        }

    }
}

namespace cli 
{
    config::AppConfig parse_args(int argc, char *argv[])
    {
        argparse::ArgumentParser parser("scanner");

        parser.add_argument("-p", "--path")
            .default_value(std::filesystem::current_path().string())
            .help("Path to scan");

        parser.add_argument("-o", "--output")
            .help("Output file path. If not specified, output will be written to 'result.txt'. Only support for the 'txt' format.");

        parser.parse_args(argc, argv);

        std::filesystem::path input_path = 
            parser.get<std::string>("--path");

        std::filesystem::path output_path;

        if (parser.is_used("--output"))
            output_path = parser.get<std::string>("--output");
        else
            output_path = input_path / "result.txt";

        validate_input_path(input_path);
        validate_output_path(output_path);

        config::AppConfig cfg;

        cfg.input_path = input_path;
        cfg.output_path = output_path;

        return cfg;
    }
}
