#include "config/ScanConfig.hpp"
#include "engine/Scanner.hpp"
#include <catch2/catch_test_macros.hpp>

#include <filesystem>
#include <fstream>
#include <system_error>

namespace fs = std::filesystem;

namespace
{
    struct TempDir
    {
        fs::path path;
        fs::path result_path;

        TempDir()
        {
            path = fs::temp_directory_path() / "scanner_test_tmp";
            result_path = path / "result.txt";
            fs::remove_all(path);
            fs::create_directories(path);
        }

        ~TempDir()
        {
            std::error_code ec;
            fs::remove_all(path, ec);
        }

        TempDir(const TempDir&) = delete;
        TempDir& operator=(const TempDir&) = delete;
    };

    void touch(const fs::path& p)
    {
        std::ofstream out{p};
        out << "test\n";
    }
};

TEST_CASE("Scanner: finds files by whitelist extensions", "[scanner]")
{
    TempDir tmp;

    touch(tmp.path / "a.cpp");
    touch(tmp.path / "b.hpp");
    touch(tmp.path / "c.txt");

    config::ScanConfig cfg;
    cfg.whitelist_files = { ".cpp", ".hpp" };

    engine::Scanner scanner;
    const auto paths = scanner.scan_directory(tmp.path, tmp.result_path, cfg);

    REQUIRE(paths.size() == 2);

    bool has_cpp = false, has_hpp = false;
    for(const auto& p : paths)
    {
        if (p.filename() == "a.cpp") has_cpp = true;
        if (p.filename() == "b.hpp") has_hpp = true;
    }

    REQUIRE(has_cpp);
    REQUIRE(has_hpp);
}

TEST_CASE("Scanner: skips directories from the blacklist", "[scanner]")
{
    TempDir tmp;

    fs::create_directories(tmp.path / "skip_me");
    touch(tmp.path / "skip_me" / "hidden.cpp");
    touch(tmp.path / "keep.cpp");

    config::ScanConfig cfg;
    cfg.whitelist_files = { ".cpp" };
    cfg.blacklist_folders = { "skip_me" };

    engine::Scanner scanner;
    const auto paths = scanner.scan_directory(tmp.path, tmp.result_path, cfg);

    REQUIRE(paths.size() == 1);
    REQUIRE(paths.front().filename() == "keep.cpp");
}

TEST_CASE("Scanner: skipping result.txt", "[scanner]")
{
    TempDir tmp;

    touch(tmp.path / "result.txt");
    touch(tmp.path / "keep.cpp");

    config::ScanConfig cfg;
    cfg.whitelist_files = { ".txt", ".cpp" };

    engine::Scanner scanner;
    const auto paths = scanner.scan_directory(tmp.path, tmp.result_path, cfg);

    REQUIRE(paths.size() == 1);
    REQUIRE(paths.front().filename() == "keep.cpp");
}

TEST_CASE("Scanner: empty whitelist - empty result")
{
    TempDir tmp;

    touch(tmp.path / "source.cpp");
    touch(tmp.path / "header.hpp");
    touch(tmp.path / "text.txt");

    engine::Scanner scanner;
    const auto paths = scanner.scan_directory(tmp.path, tmp.result_path, config::ScanConfig());

    REQUIRE(paths.empty());
}
