#ifndef FRONTEND_parser_H
#define FRONTEND_parser_H

#include "base/symbolTable.h"
#include "tokenStream.h"

namespace vlt
{
class Parser
{
public:
    Parser(DiagnosticEngine* diagEngine, SymbTable* symbolTable);

private:
    TokenStream m_tokenStream;
    SymbTable* m_symbolTable;
    DiagnosticEngine* m_diagEngine;
};
} // namespace vlt

#endif // FRONTEND_parser_H
