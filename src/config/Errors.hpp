#pragma once

#include "common/Error.hpp"

namespace config
{
enum class ConfigErrorCode
{
    PathAccessError,
    FileNotFound,
    ParseError,
    KeyNotArray,
    ElementNotString,
    UnknownError
};

class ConfigError : public common::Error
{
public:
    ConfigError(std::string message, ConfigErrorCode code) : 
        common::Error (std::move(message)), code_(code) {}

    ConfigErrorCode GetCode() const noexcept { return code_; }
private:
    ConfigErrorCode code_;
};
} // namespace config
