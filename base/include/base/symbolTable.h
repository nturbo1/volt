#ifndef BASE_INCLUDE_BASE_symbolTable_H
#define BASE_INCLUDE_BASE_symbolTable_H

#include "utils/vlt_int.h"
#include "utils/vlt_string.h"

#include <memory>
#include <string_view>

namespace vlt
{
using SymbolId = U64;
static_assert(sizeof(SymbolId) == sizeof(char*));

class IdentTable final
{
public:
    IdentTable();

    ~IdentTable() = default;
    IdentTable(const IdentTable& identTable) = delete;
    IdentTable& operator=(const IdentTable& identTable) = delete;
    IdentTable(IdentTable&& identTable) = delete;
    IdentTable& operator=(IdentTable&& identTable) = delete;

    SymbolId add(const std::string_view& ident);
    std::string_view get(SymbolId symId) const;

private:
    StringPool m_sPool;
};

class SymbTable final
{
    // TODO
};

} // namespace vlt

#endif // BASE_INCLUDE_BASE_symbolTable_H
