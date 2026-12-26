#include "include/C/tokenStream.h"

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
    return m_tokens[m_pos];
}

Token TokenStream::advance()
{
    const auto token = m_tokens[m_pos];
    const auto tokensSize = m_tokens.size();
    VLT_DASSERT(m_pos <= tokensSize);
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