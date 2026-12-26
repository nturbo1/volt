#include "base/diagnostics.h"

#include "base/source.h"
#include "utils/vlt_assert.h"
#include "utils/vlt_int.h"
#include "utils/vlt_string.h"

#include <string>

namespace vlt
{
//////////////////////////////////////////////////////////////////////////////
/// Diagnostic
//////////////////////////////////////////////////////////////////////////////
Diagnostic::Diagnostic(Source::Location loc, std::string msg, const Severity sev)
    : m_location(std::move(loc))
    , m_msg(std::move(msg))
    , m_severity(sev)
{
}

const Source::Location& Diagnostic::location() const
{
    return m_location;
}

const std::string& Diagnostic::msg() const
{
    return m_msg;
}

Diagnostic::Severity Diagnostic::severity() const
{
    return m_severity;
}

//////////////////////////////////////////////////////////////////////////////
/// LexerDiagnostic
//////////////////////////////////////////////////////////////////////////////
LexerDiagnostic::LexerDiagnostic(Source::Location loc, std::string msg, const Severity sev)
    : Diagnostic(std::move(loc), std::move(msg), sev)
{
}

std::string LexerDiagnostic::formatMsg(Kind diagnosticKind, const std::string& msg)
{
    return fromFormat(lexErrMsgs[static_cast<std::size_t>(diagnosticKind)], msg);
}

Diagnostic::Severity LexerDiagnostic::getSeverity(Kind diagnosticKind)
{
    if (const auto it = mapKindToSeverity.find(diagnosticKind); it != mapKindToSeverity.end())
        return it->second;

    VLT_DASSERT(false, "All lexer diagnostic kinds should have their severity defined!");
    return Diagnostic::Severity::Error;
}

//////////////////////////////////////////////////////////////////////////////
/// ParserDiagnostic
//////////////////////////////////////////////////////////////////////////////
ParserDiagnostic::ParserDiagnostic(Source::Location loc, std::string msg, const Severity sev)
    : Diagnostic(std::move(loc), std::move(msg), sev)
{
}

std::string ParserDiagnostic::formatMsg(Kind diagnosticKind, const std::string& msg)
{
    VLT_ASSERT("Not Implemented!");
    // TODO: JUST TO SILENCE THE COMPILER FOR NOW! REMOVE LATER!!!
    std::cout << static_cast<U32>(diagnosticKind) << msg;
    return "";
}

Diagnostic::Severity ParserDiagnostic::getSeverity(Kind diagnosticKind)
{
    VLT_ASSERT("Not Implemented!");
    // TODO: JUST TO SILENCE THE COMPILER FOR NOW! REMOVE LATER!!!
    std::cout << static_cast<U32>(diagnosticKind);
    return Severity::Error;
}

//////////////////////////////////////////////////////////////////////////////
/// SemanticDiagnostic
//////////////////////////////////////////////////////////////////////////////
SemanticDiagnostic::SemanticDiagnostic(Source::Location loc, std::string msg, const Severity sev)
    : Diagnostic(std::move(loc), std::move(msg), sev)
{
}

std::string SemanticDiagnostic::formatMsg(Kind diagnosticKind, const std::string& msg)
{
    VLT_ASSERT("Not Implemented!");
    // TODO: JUST TO SILENCE THE COMPILER FOR NOW! REMOVE LATER!!!
    std::cout << static_cast<U32>(diagnosticKind) << msg;
    return "";
}

Diagnostic::Severity SemanticDiagnostic::getSeverity(Kind diagnosticKind)
{
    VLT_ASSERT("Not Implemented!");
    // TODO: JUST TO SILENCE THE COMPILER FOR NOW! REMOVE LATER!!!
    std::cout << static_cast<U32>(diagnosticKind);
    return Severity::Error;
}

//////////////////////////////////////////////////////////////////////////////
/// DiagnosticEngine
//////////////////////////////////////////////////////////////////////////////

DiagnosticEngine::DiagnosticEngine(const U32 maxErrorCount)
    : m_maxErrorCount(maxErrorCount)
{
}

void DiagnosticEngine::handle(const LexerDiagnostic::Kind diagnosticKind,
                              const U32 srcOffset,
                              const std::optional<std::string>& optMsg)
{
    if (diagnosticKind == LexerDiagnostic::Kind::None)
        return;

    Source::Location location;
    Diagnostic::Severity severity = LexerDiagnostic::getSeverity(diagnosticKind);
    VLT_ASSERT(m_src->resolve(srcOffset, location),
               vlt::fromFormat("Failed to resolve a source offset: {}", srcOffset).c_str());
    m_mapSeverityToLexerDiagnostics[severity].emplace_back(
        location,
        LexerDiagnostic::formatMsg(diagnosticKind, (optMsg ? *optMsg : "")),
        severity);
}

void DiagnosticEngine::handle(const ParserDiagnostic::Kind diagnosticKind,
                              const U32 srcOffset,
                              const std::optional<std::string>& optMsg)
{
    if (diagnosticKind == ParserDiagnostic::Kind::None)
        return;

    Source::Location location;
    Diagnostic::Severity severity = ParserDiagnostic::getSeverity(diagnosticKind);
    VLT_ASSERT(m_src->resolve(srcOffset, location),
               vlt::fromFormat("Failed to resolve a source offset: {}", srcOffset).c_str());
    m_mapSeverityToParserDiagnostics[severity].emplace_back(
        location,
        ParserDiagnostic::formatMsg(diagnosticKind, (optMsg ? *optMsg : "")),
        severity);
}

void DiagnosticEngine::handle(const SemanticDiagnostic::Kind diagnosticKind,
                              const U32 srcOffset,
                              const std::optional<std::string>& optMsg)
{
    if (diagnosticKind == SemanticDiagnostic::Kind::None)
        return;

    Source::Location location;
    Diagnostic::Severity severity = SemanticDiagnostic::getSeverity(diagnosticKind);
    VLT_ASSERT(m_src->resolve(srcOffset, location),
               vlt::fromFormat("Failed to resolve a source offset: {}", srcOffset).c_str());
    m_mapSeverityToSemanticDiagnostics[severity].emplace_back(
        location,
        SemanticDiagnostic::formatMsg(diagnosticKind, (optMsg ? *optMsg : "")),
        severity);
}

void DiagnosticEngine::emit(std::ostream& out)
{
    if (emitLexerDiagnostics(out))
        return;
    if (emitParserDiagnostics(out))
        return;

    emitSemanticDiagnostics(out);
}

bool DiagnosticEngine::emitLexerDiagnostics(std::ostream& out)
{
    return emitDiagnostics(m_mapSeverityToLexerDiagnostics, out);
}

bool DiagnosticEngine::emitParserDiagnostics(std::ostream& out)
{
    return emitDiagnostics(m_mapSeverityToParserDiagnostics, out);
}

bool DiagnosticEngine::emitSemanticDiagnostics(std::ostream& out)
{
    return emitDiagnostics(m_mapSeverityToSemanticDiagnostics, out);
}
} // namespace vlt
