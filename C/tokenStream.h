#ifndef C_tokenStream_H
#define C_tokenStream_H

#include "preprocessor.h"

namespace vlt
{
class TokenStream
{
public:
    [[nodiscard]] Token peek();
    Token advance();

private:
    Preprocessor m_pp;
};
} // namespace vlt

#endif // C_tokenStream_H