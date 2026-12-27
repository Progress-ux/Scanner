add_library(scanner_common INTERFACE)

target_include_directories(scanner_common INTERFACE
    $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/src>
)
