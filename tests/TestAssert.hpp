#pragma once

#include <cmath>
#include <iostream>
#include <stdexcept>
#include <string>

#define CHRONOS_ASSERT(cond)                                                               \
    do {                                                                                   \
        if (!(cond)) {                                                                     \
            throw std::runtime_error(std::string("Assertion failed: ") + #cond + " (" +    \
                                     __FILE__ + ":" + std::to_string(__LINE__) + ")");     \
        }                                                                                  \
    } while (false)

#define CHRONOS_ASSERT_NEAR(a, b, eps)                                                     \
    do {                                                                                   \
        if (std::fabs((a) - (b)) > (eps)) {                                                \
            throw std::runtime_error(std::string("Assertion near failed: ") + #a + " vs " + \
                                     #b + " (" + __FILE__ + ":" +                          \
                                     std::to_string(__LINE__) + ")");                      \
        }                                                                                  \
    } while (false)

#define RUN_TEST(fn)                                                                       \
    do {                                                                                   \
        fn();                                                                              \
        std::cout << "[PASS] " << #fn << "\n";                                             \
        passed++;                                                                          \
    } while (false)
