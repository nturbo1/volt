#include "compiler.h"

namespace vlt
{
Compiler::Compiler(std::string sourcePath)
    : m_src(std::move(sourcePath))
{
}

Source& Compiler::source()
{
    return m_src;
}

IdentTable& Compiler::identTable()
{
    return m_identTable;
}

SymbTable& Compiler::symbTable()
{
    return m_symbTable;
}

DiagnosticEngine& Compiler::diagEngine()
{
    return m_diagEngine;
}

} // namespace vlt