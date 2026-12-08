#include "bytesSource.h"

#include "vlt_assert.h"

#include <cstddef>
#include <filesystem>
#include <optional>

namespace vlt::frontend
{
constexpr auto maxFileSize = 5242880; // in bytes

//////////////////////////////////////////////////////////////////////////
/// FileBufferedBytesSource
//////////////////////////////////////////////////////////////////////////
FileBufferedBytesSource::FileBufferedBytesSource(const std::filesystem::path& filepath)
    : m_ifs(filepath, std::ios::binary)
{
    if (!m_ifs.is_open())
        m_err = true;

    const auto fileSize = std::filesystem::file_size(filepath);
    VLT_ASSERT(fileSize <= maxFileSize, "Maybe you should use memory mapping for large files?");
    m_bytes.reserve(fileSize);
    m_ifs.read(reinterpret_cast<char*>(m_bytes.data()), fileSize);
}

std::optional<std::byte> FileBufferedBytesSource::next()
{
    if (m_bytes.empty() || eos())
        return std::nullopt;

    const auto nextByte = m_bytes[m_pos];
    m_pos++;
    return nextByte;
}

std::optional<std::byte> FileBufferedBytesSource::peek()
{
    if (m_bytes.empty() || eos())
        return std::nullopt;

    return m_bytes[m_pos];
}

bool FileBufferedBytesSource::eos()
{
    const auto bytesSize = m_bytes.size();
    VLT_DASSERT(m_pos <= bytesSize);
    return m_pos == bytesSize;
}

bool FileBufferedBytesSource::hasError()
{
    return m_err;
}

} // namespace vlt::frontend