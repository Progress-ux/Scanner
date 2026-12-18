cmake_minimum_required(VERSION 3.28)

project(scanner
    VERSION 0.1.0
    DESCRIPTION "Cross platform scanner"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(FetchContent)

set(FETCHCONTENT_QUIET FALSE)

FetchContent_Declare(
    tomlplusplus
    GIT_REPOSITORY https://github.com/marzer/tomlplusplus.git
    GIT_TAG        v3.5.1
    GIT_PROGRESS TRUE
)
FetchContent_MakeAvailable(tomlplusplus)

add_executable(${PROJECT_NAME} 
    main.cpp
    Scanner.cpp
    ConfigReader.cpp
)

target_link_libraries(${PROJECT_NAME} tomlplusplus::tomlplusplus)
