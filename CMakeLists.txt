cmake_minimum_required(VERSION 3.28)

project(scanner
    VERSION 0.1.4
    HOMEPAGE_URL "https://github.com/Progress-ux/Scanner"
    DESCRIPTION "Cross platform scanner"
    LANGUAGES CXX
)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")

include(ProjectSettings)
include(CompilerOptions)
include(Dependencies)

add_subdirectory(src)

add_executable(${PROJECT_NAME} src/main.cpp)

target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(${PROJECT_NAME} PRIVATE
    scanner_engine
    scanner_config
    scanner_parser
    scanner_application
    scanner_warnings
    argparse
)

if(SCANNER_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
