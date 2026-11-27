#ifndef INCLUDE_VLT_ASSERT_H
#define INCLUDE_VLT_ASSERT_H

#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <source_location>

namespace vlt
{
inline void printAssertionLocation(const char* expression,
                                   const std::source_location& location) noexcept
{
    std::fprintf(stderr,
                 "Assertion failed: %s\n"
                 "  Location: %s:%llu:%llu\n"
                 "  Function: %s\n",
                 expression,
                 location.file_name(),
                 static_cast<unsigned long long>(location.line()),
                 static_cast<unsigned long long>(location.column()),
                 location.function_name());
}

[[noreturn]] inline void assertion_failed(const char* expression,
                                          const std::source_location& location) noexcept
{
    printAssertionLocation(expression, location);

    std::fflush(stderr);
    std::abort();
}

[[noreturn]] inline void assertion_failed(const char* expression,
                                          const std::source_location& location,
                                          const char* format,
                                          ...) noexcept
{
    printAssertionLocation(expression, location);

    std::fputs("  Message: ", stderr);

    std::va_list args;
    va_start(args, format);
    std::vfprintf(stderr, format, args);
    va_end(args);

    std::fputc('\n', stderr);

    std::fflush(stderr);
    std::abort();
}
} // namespace vlt

#define VLT_ASSERT(condition, ...)                                                                 \
    do                                                                                             \
    {                                                                                              \
        if (!(condition))                                                                          \
        {                                                                                          \
            ::vlt::assertion_failed(#condition,                                                    \
                                    std::source_location::current() __VA_OPT__(, __VA_ARGS__));    \
        }                                                                                          \
    } while (false)

#ifndef NDEBUG

#define VLT_DASSERT(condition, ...) VLT_ASSERT(condition __VA_OPT__(, __VA_ARGS__))

#else

#define VLT_DASSERT(...)                                                                           \
    do                                                                                             \
    {                                                                                              \
    } while (false)

#endif

#endif // INCLUDE_VLT_ASSERT_H
