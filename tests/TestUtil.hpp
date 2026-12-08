#pragma once

#include <iostream>

inline int g_check = 0;
inline int g_failures = 0;

#define CHECK(expr)                                                                            \
    do                                                                                         \
    {                                                                                          \
        ++g_check;                                                                             \
        if (!(expr))                                                                           \
        {                                                                                      \
            ++g_failures;                                                                      \
            std::cerr << __FILE__ << ":" << __LINE__ << ": CHECK failed: " #expr << std::endl; \
        }                                                                                      \
    } while (0)

#define CHECK_THROWS(expr)                                                                            \
    do                                                                                                \
    {                                                                                                 \
        ++g_check;                                                                                    \
        bool thrown = false;                                                                          \
        try                                                                                           \
        {                                                                                             \
            (void)(expr);                                                                             \
        }                                                                                             \
        catch (const std::exception &)                                                                \
        {                                                                                             \
            thrown = true;                                                                            \
        }                                                                                             \
        if (!thrown)                                                                                  \
        {                                                                                             \
            ++g_failures;                                                                             \
            std::cerr << __FILE__ << ":" << __LINE__ << ": CHECK_THROWS failed: " #expr << std::endl; \
        }                                                                                             \
    } while (0)

inline int testSummary(const char *testName)
{
    std::cout << testName << ": " << g_check << " checks, " << g_failures << " failures" << std::endl;
    return g_failures;
}
