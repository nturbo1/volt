#include "base/source.h"

#include "utils/vlt_assert.h"
#include "utils/vlt_int.h"
#include "utils/vlt_string.h"

#include <filesystem>
#include <fstream>
#include <iterator>
#include <map>
#include <memory>
#include <ranges>
#include <string>

namespace vlt
{
constexpr auto maxFileSize = 5242880; // in bytes
constexpr auto shouldHaveAtLeastMainSourceFileMsg
    = "Should have at least one file, which is the main source file!";

Source::Source(std::string path)
{
    constexpr auto mainFileOffset = 0;
    m_mapStartOffsetToFile.emplace(mainFileOffset, File(std::move(path), mainFileOffset));
}

Source::Location::Location(std::string fpath, const U32 col, const U32 ln)
    : filepath(std::move(fpath))
    , column{ col }
    , line{ ln }
{
}

Source::File::File(std::string filepath, const U32 sOffset)
    : startOffset{ sOffset }
    , path(std::move(filepath))
{
    VLT_ASSERT(!path.empty(), "A source filepath can't be empty!");
    auto ifs = std::ifstream(path, std::ios::binary);
    VLT_ASSERT(ifs && ifs.is_open(), vlt::fromFormat("Failed to open file %s", path).c_str());

    const auto fileSize = std::filesystem::file_size(path);
    VLT_ASSERT(fileSize <= maxFileSize, "Maybe you should use memory mapping for large files?");
    auto bytesBuff = std::make_unique<char[]>(fileSize);
    VLT_DASSERT(bytesBuff);
    VLT_ASSERT(ifs.read(bytesBuff.get(), fileSize),
               vlt::fromFormat("Failed to read the bytes of file %s", path).c_str());

    // Set field values
    bytes = std::move(bytesBuff);
    size = fileSize;
}

bool Source::appendSourceFile(const std::string& filepath)
{
    VLT_DASSERT(!m_mapStartOffsetToFile.empty(), shouldHaveAtLeastMainSourceFileMsg);
    const auto lastFileIt = m_mapStartOffsetToFile.rbegin();
    const auto startOffsetNewFile = lastFileIt->first + lastFileIt->second.size;
    m_mapStartOffsetToFile.emplace(startOffsetNewFile, File(filepath, startOffsetNewFile));

    return true;
}

Source::File& Source::getMainFile()
{
    VLT_DASSERT(!m_mapStartOffsetToFile.empty(), shouldHaveAtLeastMainSourceFileMsg);
    return m_mapStartOffsetToFile.begin()->second;
}

bool Source::resolve(const U32 globalSourceOffset, Location& location) const
{
    VLT_DASSERT(!m_mapStartOffsetToFile.empty(), shouldHaveAtLeastMainSourceFileMsg);
    const auto& [fileStartOffset, file]
        = *std::prev(m_mapStartOffsetToFile.upper_bound(globalSourceOffset));

    const auto localOffset{ globalSourceOffset - fileStartOffset };
    const auto& lineOffsets = file.lineOffsets;
    const auto itNextLineOffset{ lineOffsets.upper_bound(localOffset) };
    if (lineOffsets.empty())
    {
        VLT_DASSERT(file.size == 0, "An empty file can't have line offsets.");
        return false;
    }

    const auto lineOffset{ *(std::prev(itNextLineOffset)) };
    const auto columnOffset{ localOffset - lineOffset };

    location.filepath = file.path;
    location.column = columnOffset + 1;
    location.line = lineOffset + 1;

    return true;
}

std::ostream& operator<<(std::ostream& os, const Source::Location& location)
{
    os << location.filepath << ":" << location.line << ":" << location.column;
    return os;
}
} // namespace vlt
