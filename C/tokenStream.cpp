#include "include/C/tokenStream.h"

#include "base/diagnostics.h"
#include "base/source.h"
#include "base/symbolTable.h"
#include "utils/vlt_assert.h"

namespace vlt
{
TokenStream::TokenStream(Source& source, DiagnosticEngine& diagEngine, IdentTable& identTable)
    : m_pp(source, diagEngine, identTable)
{
    VLT_DASSERT(m_pos == 0);
    m_tokens.push_back(m_pp.next());
}

Token TokenStream::peek() const
{
    VLT_DASSERT(m_pos < m_tokens.size());
    return m_tokens[m_pos];
}

Token TokenStream::advance()
{
    const auto tokensSize = m_tokens.size();
    VLT_DASSERT(m_pos < tokensSize);
    const auto token = m_tokens[m_pos];
    if (m_pos == tokensSize - 1)
    {
        if (token.kind == TokenKind::Eof)
            return token;

        m_tokens.push_back(m_pp.next());
    }

    m_pos++;

    return token;
}

} // namespace vlt