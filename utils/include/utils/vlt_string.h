#ifndef INCLUDE_VLT_STRING_H
#define INCLUDE_VLT_STRING_H

#include <format>
#include <memory_resource>
#include <string_view>
#include <unordered_map>
#include <unordered_set>

namespace vlt
{
template<typename... Args>
std::string fromFormat(const std::string_view fmt, const Args&... args)
{
    return std::vformat(fmt, std::make_format_args(args...));
}

class StringPool
{
public:
    const char* intern(std::string_view str);
    std::string_view resolve(const char* strRef) const;

private:
    std::pmr::monotonic_buffer_resource m_arena{ 65536 };
    std::unordered_set<std::string_view> m_pool;
    // TODO: This doesn't look right to have a separate hash map just to be able to quickly retrieve
    //       the reference and size of an existing string in the pool by a pointer to the string.
    //       However, I don't want to spend time perfecting the implementation of this string pool
    //       at this moment and am, rather, excited to implement the juicy compiler stuff :).
    std::unordered_map<const char*, std::size_t> m_mapStrRefToSize;
};

} // namespace vlt

#endif // INCLUDE_VLT_STRING_H
