add_library(scanner_application STATIC
    Application.cpp
)

target_include_directories(scanner_application PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(scanner_application
    PUBLIC  scanner_engine scanner_config scanner_parser
    PRIVATE scanner_warnings
)
