#pragma once

#include "config/AppConfig.hpp"
#include "config/ConfigReader.hpp"
#include "engine/ResultWriter.hpp"
#include "engine/Scanner.hpp"

namespace application
{
    class Application
    {
    public:
        /**
         * Entry point for a scanning scenario
         *
         *  @param argc Number of command-line arguments
         *  @param argv Array of command-line arguments
         *
         *  @return 0 upon successful completion; 1 otherwise         
         *  @warning In the event of an error, a message is printed to stderr; exceptions are not propagated outward
         */
        int run(int argc, char *argv[]);
    private:
        engine::Scanner scanner;
        engine::ResultWriter writer;

        config::ConfigReader reader;
        config::AppConfig appCfg;

    };
}
