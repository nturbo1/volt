#include "utils/vlt_string.h"

#include "utils/vlt_assert.h"

#include <cstring>
#include <string_view>

namespace vlt
{
const char* StringPool::intern(const std::string_view str)
{
    if (str.empty())
        return nullptr;
    if (const auto it = m_pool.find(str); it != m_pool.end())
        return it->data();

    const auto strSize = str.size();
    auto strBuff = static_cast<char*>(m_arena.allocate(strSize, 1));
    VLT_DASSERT(strBuff);
    const auto destBuff = std::memcpy(strBuff, str.data(), strSize);
    // ensure the string bytes are copied into the correct address
    VLT_DASSERT(destBuff == strBuff);
    const auto [itSp, insertedToSp] = m_pool.emplace(strBuff, strSize);
    VLT_DASSERT(insertedToSp);
    const auto [itSRefToSize, insertedToSRefToSizeMap]
        = m_mapStrRefToSize.emplace(strBuff, strSize);
    VLT_DASSERT(insertedToSRefToSizeMap);
    const auto strRef = itSRefToSize->first;
    VLT_DASSERT(strRef == itSp->data());
    VLT_DASSERT(itSRefToSize->second == itSp->size());

    return strRef;
}

std::string_view StringPool::resolve(const char* strRef) const
{
    if (const auto it = m_mapStrRefToSize.find(strRef); it != m_mapStrRefToSize.end())
        return { it->first, it->second };

    return { nullptr, 0 };
}
} // namespace vlt
