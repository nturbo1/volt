#ifndef FRONTEND_source_H
#define FRONTEND_source_H

#include "utils/vlt_int.h"

#include <map>
#include <memory>
#include <set>
#include <string>

namespace vlt
{
/// Represents one source file or a translation unit.
class Source
{
public:
    struct File
    {
        const U32 startOffset = 0;
        /// filepath
        const std::string path;
        /// Raw file bytes.
        std::unique_ptr<const char[]> bytes;
        /// file size
        U32 size;
        /// Keeps track of line offsets from the file bytes.
        /// Offsets lie in [0, `size`) where `size` is the file size.
        std::set<U32> lineOffsets;

        explicit File(std::string filepath, U32 sOffset);
    };

    struct Location
    {
        // TODO: maybe std::string_view???
        std::string filepath;
        U32 column;
        U32 line;

        Location() = default;
        Location(std::string fpath, U32 col, U32 ln);
    };

    explicit Source(std::string path);

    bool appendSourceFile(const std::string& filepath);
    File& getMainFile();
    bool resolve(U32 globalSourceOffset, Location& location) const;

private:
    /// @brief 1-1 map between a start offset and a corresponding file considering that the files
    ///        placed virtually in a contiguous slot of memory in the order they're put in the map.
    ///
    /// @note The files are ordered in such a way that the first one is the main source file or the
    ///       one that is considered as a translation unit. The rest of the files are
    ///       placed/appended in the order of their appearance in the main source file. So, for
    ///       instance, for C source files, a translation unit file is the main source file, so it's
    ///       pushed first. And the following files in the list are the ones included or copy-pasted
    ///       by the pre-processor as they appear in the source file by the #include pre-processor
    ///       directive.
    std::map<U32, File> m_mapStartOffsetToFile;
};

std::ostream& operator<<(std::ostream& os, const Source::Location& location);
} // namespace vlt

#endif // FRONTEND_source_H