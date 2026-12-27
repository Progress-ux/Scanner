#pragma once

#include "common/Error.hpp"

namespace engine
{
enum class EngineErrorCode
{
    OutputStatusError,
    OutputIsDirectory,
    OutputOpenError,
    OutputWriteError,
    OutputCloseError
};

class EngineError : public common::Error
{
public:
    EngineError(std::string message, EngineErrorCode code) : 
        common::Error (std::move(message)), code_(code) {}

    EngineErrorCode GetCode() const noexcept { return code_; }
private:
    EngineErrorCode code_;
};
} // namespace engine
