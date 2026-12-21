add_library(scanner_config STATIC
    ConfigReader.cpp
)

target_include_directories(scanner_config PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(scanner_config
    PUBLIC  tomlplusplus::tomlplusplus
    PRIVATE scanner_warnings
)
