#ifndef C_tokenStream_H
#define C_tokenStream_H

#include "base/diagnostics.h"
#include "base/source.h"
#include "base/symbolTable.h"
#include "preprocessor.h"

#include <vector>

namespace vlt
{
class TokenStream
{
public:
    TokenStream(Source& source, DiagnosticEngine& diagEngine, IdentTable& identTable);

    [[nodiscard]] Token peek() const;
    Token advance();

private:
    Preprocessor m_pp;
    U32 m_pos = 0; // current token position
    std::vector<Token> m_tokens;
};
} // namespace vlt

#endif // C_tokenStream_H