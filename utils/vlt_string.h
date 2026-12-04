#ifndef UTILS_VLT_STRING_H
#define UTILS_VLT_STRING_H

#include <format>
#include <string_view>

namespace vlt::string
{
template<typename... Args>
std::string fromFormat(const std::string_view fmt, const Args&... args)
{
    return std::vformat(fmt, std::make_format_args(args...));
}

} // namespace vlt::string

#endif // UTILS_VLT_STRING_H
