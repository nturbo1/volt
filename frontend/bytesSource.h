#ifndef FRONTEND_BYTE_SOURCE_H
#define FRONTEND_BYTE_SOURCE_H

#include <cstddef>
#include <filesystem>
#include <fstream>
#include <optional>
#include <vector>

namespace vlt::frontend
{
class IBytesSource
{
public:
    virtual ~IBytesSource() = default;

    // Returns the byte at the current position and advances the position in the sequence.
    virtual std::optional<std::byte> next() = 0;
    // Returns the byte at the current position in the sequence.
    virtual std::optional<std::byte> peek() = 0;
    // Returns true if the end of the source has been reached.
    virtual bool eos() = 0;
    virtual bool hasError() = 0;
};

class FileBufferedBytesSource : public IBytesSource
{
public:
    explicit FileBufferedBytesSource(const std::filesystem::path& filepath);

    std::optional<std::byte> next() override;
    std::optional<std::byte> peek() override;
    bool eos() override;
    bool hasError() override;

private:
    std::ifstream m_ifs;
    bool m_err = false;
    std::size_t m_pos = 0;
    std::vector<std::byte> m_bytes;
};
} // namespace vlt::frontend

#endif // FRONTEND_BYTE_SOURCE_H
