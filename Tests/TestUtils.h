#pragma once

#include <cstdlib>
#include <iostream>
#include <string_view>

inline void Require(bool condition, std::string_view message)
{
    if (condition)
    {
        return;
    }

    std::cerr << "Test failure: " << message << std::endl;
    std::abort();
}
