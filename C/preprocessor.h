#ifndef C_preprocessor_H
#define C_preprocessor_H

#include "base/diagnostics.h"
#include "base/source.h"
#include "base/symbolTable.h"
#include "scanner.h"
#include "token.h"

namespace vlt
{
class Preprocessor
{
public:
    Preprocessor(Source& src, DiagnosticEngine& diagEngine, IdentTable& identTable);

    Token next();

    enum class Directive
    {
        If,
        Ifdef,
        Ifndef,
        Elif,
        Else,
        Endif,
        Include,
        Define,
        Undef,
        Line,
        Error,
        Pragma
    };

private:
    std::vector<Scanner> m_scannerStack;
    Source& m_src;
    DiagnosticEngine& m_diagEngine;
    IdentTable& m_identTable;
    // TODO: macro expansion
};
} // namespace vlt

#endif // C_preprocessor_H
