#pragma once

#include "config/AppConfig.hpp"

namespace cli
{
    /**
     *  Parses command-line arguments into an AppConfig object. 
     *
     *  Supported syntax:
     *
     *     scanner                             — scan the current directory
     *     scanner -p <dir> | --path <dir>     — scan the specified directory
     *     scanner -o <file> | --output <file> — output the results to the specified file
     *
     *
     *  Default output_path — scanning directory / result.txt
     *
     *  @param argc Number of arguments
     *  @param argv Array of arguments
     *
     *  @return An AppConfig object with input_path and output_path populated
     *
     *  @throws std::runtime_error
     *         If input or output path validation fails.
     *
     *  @throws std::filesystem::filesystem_error
     *         If a filesystem operation fails.
     *
     *  @throws std::exception
     *         If argument parsing fails.
     *
     */
    config::AppConfig parse_args(int argc, char *argv[]);
}
