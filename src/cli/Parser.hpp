#pragma once

#include "AppConfig.hpp"

namespace cli
{
    /**
     *  Parses command-line arguments into an AppConfig object. 
     *
     *  Supported syntax:
     *
     *     scanner              — scan the current directory
     *     scanner <path>       — scan the specified directory
     *
     *  The default output_path is current_path() / "result.txt". 
     *
     *  @param argc Number of arguments
     *  @param argv Array of arguments
     *
     *  @return An AppConfig object with input_path and output_path populated
     *
     *  @throws std::runtime_error if more than one argument is provided,
     *          or if the specified path does not exist or is not a directory
     */
    config::AppConfig parse_args(int argc, char *argv[]);
}
