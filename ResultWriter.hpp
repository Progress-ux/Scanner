#pragma once

#include <filesystem>
#include <vector>

namespace engine
{
    /// Saving the scan result to a file    
    class ResultWriter
    {
    public:
        /**
         *  Writes the contents of files from the array into a single result file
         *
         *  @param out_path Path to result file
         *
         *  @param paths Array of file contents paths
         *
         *  @throws std::runtime_error if out_path is a directory or the output file cannot open stream for writing
         *
         *  @warning If the read file fails to open, it is silently skipped
         */
        void write(
            const std::filesystem::path& out_path, 
            const std::vector<std::filesystem::path>& paths
        );
    };
}
