add_library(scanner_engine STATIC
    Scanner.cpp
    ResultWriter.cpp
)

target_include_directories(scanner_engine PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(scanner_engine
    PUBLIC  scanner_config
    PRIVATE scanner_warnings
)
