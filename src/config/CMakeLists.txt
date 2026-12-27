add_library(scanner_config STATIC
    ConfigReader.cpp
)

target_include_directories(scanner_config PUBLIC
    $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/src>
)

target_link_libraries(scanner_config
    PUBLIC  tomlplusplus::tomlplusplus
    PRIVATE scanner_warnings
)
