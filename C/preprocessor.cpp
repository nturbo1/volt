#include "preprocessor.h"

#include "base/diagnostics.h"
#include "base/source.h"
#include "token.h"
#include "utils/vlt_assert.h"

namespace vlt
{
Preprocessor::Preprocessor(Source& src, DiagnosticEngine& diagEngine, IdentTable& identTable)
    : m_src(src)
    , m_diagEngine(diagEngine)
    , m_identTable(identTable)
{
    // Push a scanner of the first and main source file.
    m_scannerStack.emplace_back(m_src.getMainFile(), m_identTable, m_diagEngine);
}

Token Preprocessor::next()
{
    VLT_DASSERT(!m_scannerStack.empty(),
                "Preprocessor scanner stack should always have the main/parent source file!");
    auto* scanner = &(m_scannerStack.back());
    auto token = scanner->scan();
    while (token.kind == TokenKind::Eof)
    {
        // Never pop the main/root source file
        if (m_scannerStack.size() == 1) // processing the main/outermost source file
            return { TokenKind::Eof, token.offset };

        m_scannerStack.pop_back();
        scanner = &(m_scannerStack.back());
        token = scanner->scan();
    }

    if (token.kind == TokenKind::puncHash)
    {
        token = scanner->scan();
        if (token.kind != TokenKind::Ident)
        {
            m_diagEngine.handle(LexerDiagnostic::Kind::InvalidPreprocessorDirective,
                                token.offset,
                                "unknown preprocessor directive");
            return { TokenKind::Error, token.offset };
        }
        // TODO: process the PP directive
        VLT_ASSERT("FIXME: Implement preprocessor directive processing!");
    }
    else if (token.kind == TokenKind::Ident)
    {
        // TODO: check if it's a macro and process/expand it if it is
        VLT_ASSERT("FIXME: Implement macro expansion!");
    }

    return token;
}
} // namespace vlt
