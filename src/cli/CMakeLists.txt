add_library(scanner_parser STATIC
    Parser.cpp
)

target_include_directories(scanner_parser PUBLIC
    $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/src>
)

target_link_libraries(scanner_parser
    PUBLIC scanner_config
    PRIVATE scanner_warnings argparse
)
