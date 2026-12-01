#pragma once

#include <string_view>

namespace Quanta
{
    // The engine version, e.g. "0.1.0".
    std::string_view Version();

    // Prints a greeting so we know the engine linked correctly.
    void SayHello();
}
