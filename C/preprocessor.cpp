#include "include/C/preprocessor.h"

#include "base/diagnostics.h"
#include "base/source.h"
#include "include/C/token.h"
#include "utils/vlt_assert.h"

#include <optional>
#include <string>

namespace vlt
{
Preprocessor::ScannerContext::ScannerContext(Scanner s,
                                             const Source::File& f,
                                             const NewLineHandler newLineHandler,
                                             const IdentHandler identHandler,
                                             const DiagnosticHandler diagHandler)
    : scanner(std::move(s))
    , file(f)
    , handleNewLine(newLineHandler)
    , handleIdent(identHandler)
    , handleDiagnostic(diagHandler)
{
}

Preprocessor::Preprocessor(Source& src, DiagnosticEngine& diagEngine, IdentTable& identTable)
    : m_src(src)
    , m_diagEngine(diagEngine)
    , m_identTable(identTable)
{
    // Push a scanner of the first and main source file.
    auto& mainFile = m_src.getMainFile();
    const std::span bytes = { mainFile.bytes.get(), mainFile.size };
    const NewLineHandler handleNewLine
        = [&mainFile](const U32 lineStartOffset) { mainFile.lineOffsets.insert(lineStartOffset); };
    const IdentHandler handleIdent
        = [this](const std::string_view ident) { m_identTable.add(ident); };
    const DiagnosticHandler handleDiagnostic{
        [&mainFile, this](const LexerDiagnostic::Kind diagnostic,
                          const U32 localOffset,
                          const std::optional<std::string>& optMsg = std::nullopt)
        { m_diagEngine.handle(diagnostic, (mainFile.startOffset + localOffset), optMsg); }
    };
    m_scannerStack.emplace_back(Scanner(bytes, handleNewLine, handleIdent, handleDiagnostic),
                                mainFile,
                                handleNewLine,
                                handleIdent,
                                handleDiagnostic);
}

Token Preprocessor::next()
{
    VLT_DASSERT(!m_scannerStack.empty(),
                "Preprocessor scanner stack should always have the main/parent source file!");
    auto& scannerContext = m_scannerStack.back();
    auto* scanner = &(scannerContext.scanner);
    auto [tokenKind, tokenLocalOffset] = scanner->scan();
    while (tokenKind == TokenKind::Eof)
    {
        // Never pop the main/root source file
        if (m_scannerStack.size() == 1) // processing the main/outermost source file
            return { TokenKind::Eof, tokenLocalOffset };

        m_scannerStack.pop_back();
        scanner = &(m_scannerStack.back().scanner);
        tokenKind = scanner->scan().first;
    }

    if (tokenKind == TokenKind::puncHash)
    {
        const auto [ppDirectiveKind, ppDirectiveLocalOffset] = scanner->scan();
        if (ppDirectiveKind != TokenKind::Ident)
        {
            m_diagEngine.handle(LexerDiagnostic::Kind::InvalidPreprocessorDirective,
                                tokenLocalOffset,
                                "unknown preprocessor directive");
            return { TokenKind::Error, ppDirectiveLocalOffset };
        }
        // TODO: process the PP directive
        VLT_ASSERT("FIXME: Implement preprocessor directive processing!");
    }
    else if (tokenKind == TokenKind::Ident)
    {
        // TODO: check if it's a macro and process/expand it if it is
        VLT_ASSERT("FIXME: Implement macro expansion!");
    }

    return { tokenKind, (scannerContext.file.startOffset + tokenLocalOffset) };
}
} // namespace vlt
