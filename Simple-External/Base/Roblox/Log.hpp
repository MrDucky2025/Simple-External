#pragma once
#include <iostream>

namespace logger {

    inline void check(const char* name, bool valid) {
        std::cout << (valid ? "found " : "couldn't find ") << name << '\n';
    }

    inline void info(const char* msg) {
        std::cout << msg << '\n';
    }

}