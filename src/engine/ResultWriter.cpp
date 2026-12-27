#include "engine/ResultWriter.hpp"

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

        if (ec && ec != std::errc::no_such_file_or_directory)
            throw std::runtime_error(
                "Failed to get output file status: " +
                out_path.string() + ": " + ec.message()
            );

        if (is_dir)
            throw std::runtime_error("The outgoing file cannot be a directory");

        std::ofstream out {out_path};
        if (!out)
            throw std::runtime_error("Cannot open out file!");

        for (const auto& path : paths)
        {
            std::ifstream read_file {path};
            if (!read_file)
            {
                out << "Cannot open file: " << path << '\n';
                out << "-------------------\n\n";
                continue;
            }

            std::string line;

            out << path << '\n';
            while (std::getline(read_file, line))
                out << line << '\n';

            if (read_file.bad())
                out << "I/O error reading file: " << path << '\n';

            else if (read_file.fail() && !read_file.eof())
                out << "Parse/read error in file: " << path << '\n';

            out << "-------------------\n\n";

            out.flush();
            if (!out)
                throw std::runtime_error("Error writing output file!");
        }
        out.close();
        if (out.fail())
            throw std::runtime_error("Error closing output file");
    }
}
