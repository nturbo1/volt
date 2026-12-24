#include "base/symbolTable.h"

#include "utils/vlt_assert.h"

namespace vlt
{
IdentTable::IdentTable() { }

SymbolId IdentTable::add(const std::string_view& ident)
{
    return reinterpret_cast<SymbolId>(m_sPool.intern(ident));
}

std::string_view IdentTable::get(const SymbolId symId) const
{
    return m_sPool.resolve(reinterpret_cast<char*>(symId));
}
} // namespace vlt
