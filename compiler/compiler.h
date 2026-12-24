#ifndef COMPILER_compilerInstance_H
#define COMPILER_compilerInstance_H

#include "base/diagnostics.h"
#include "base/symbolTable.h"

#include <string>

namespace vlt
{
class Compiler
{
public:
    explicit Compiler(std::string sourcePath);

    Source& source();
    IdentTable& identTable();
    SymbTable& symbTable();
    DiagnosticEngine& diagEngine();

private:
    // TODO: compiler options (e.g. configs from cli args)
    Source m_src;
    IdentTable m_identTable;
    SymbTable m_symbTable;
    DiagnosticEngine m_diagEngine;
};
} // namespace vlt

#endif // COMPILER_compilerInstance_H