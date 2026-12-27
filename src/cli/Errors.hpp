#pragma once

#include "common/Error.hpp"

namespace cli 
{
enum class CliErrorCode
{
    PathNotFound,
    PathNotDirectory,
    BadOutputExcension,
    OutputParentMissing
};

class CliError : public common::Error
{
public:
    CliError(std::string message, CliErrorCode code) : 
        common::Error (std::move(message)), code_(code) {}

    CliErrorCode GetCode() const noexcept { return code_; }
private:
    CliErrorCode code_;
};
} // namespace cli
