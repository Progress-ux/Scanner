#include "ResultWriter.hpp"

#include <filesystem>
#include <fstream>
#include <stdexcept>
#include <string>
#include <system_error>

namespace engine
{
    void ResultWriter::write(
        const std::filesystem::path& out_path, 
        const std::vector<std::filesystem::path>& paths
    )
    {
        std::error_code ec;
        const bool is_dir = std::filesystem::is_directory(out_path, ec);

        if (ec)
            throw std::runtime_error("Cannot check path '" + out_path.string() + "': " + ec.message());

        if (is_dir)
            throw std::runtime_error("The outgoing file cannot be a directory");

        std::ofstream out {out_path};
        if (!out)
            throw std::runtime_error("Cannot open out file!");

        std::string line;
        //! TODO: Check the file for reading and provide feedback in case of an error
        for (const auto& path : paths)
        {
            std::ifstream read_file {path};
            if (!read_file)
                continue;

            out << path << '\n';
            while (std::getline(read_file, line))
                out << line << '\n';
            out << "-------------------\n\n";
        }
    }
}
