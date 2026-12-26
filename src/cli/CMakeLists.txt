add_library(scanner_parser STATIC
    Parser.cpp
)

target_include_directories(scanner_parser PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(scanner_parser
    PUBLIC scanner_config
    PRIVATE scanner_warnings argparse
)
