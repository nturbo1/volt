#ifndef BASE_INCLUDE_BASE_diagnostics_H
#define BASE_INCLUDE_BASE_diagnostics_H

#include "base/source.h"
#include "utils/vlt_assert.h"
#include "utils/vlt_int.h"

#include <array>
#include <filesystem>
#include <iostream>
#include <optional>
#include <string>
#include <type_traits>
#include <unordered_map>
#include <vector>

namespace vlt
{
///////////////////////////////////////////////////////////////////////////////////////////
/// Diagnostic
///////////////////////////////////////////////////////////////////////////////////////////
class Diagnostic
{
public:
    /// @note The order of the severity values matter: the severity grows as the value increases
    enum class Severity
    {
        Warning,
        Error,
        Fatal
    };
    enum class Kind
    {
        Lexer,
        Parser,
        Semantic
    };

    Diagnostic(Source::Location loc, std::string msg, Severity sev = Severity::Error);

    const Source::Location& location() const;
    const std::string& msg() const;
    Severity severity() const;

private:
    Source::Location m_location;
    std::string m_msg;
    Severity m_severity = Severity::Error;
};

///////////////////////////////////////////////////////////////////////////////////////////
/// LexerDiagnostic
///////////////////////////////////////////////////////////////////////////////////////////
class LexerDiagnostic : public Diagnostic
{
public:
    enum class Kind
    {
        None,
        InvalidIdent,
        InvalidDecimalLit,
        UnclosedMultiLineComment,
        // PP diagnostic kind
        InvalidPreprocessorDirective,
        Count
    };

    LexerDiagnostic(Source::Location loc, std::string msg, Severity sev = Severity::Error);

    static std::string formatMsg(Kind diagnosticKind, const std::string& msg);
    static Severity getSeverity(Kind diagnosticKind);

private:
    static constexpr auto lexErrMsgs = []()
    {
        std::array<const char*, static_cast<std::size_t>(Kind::Count)> msgs{};
        msgs[static_cast<std::size_t>(Kind::None)] = "";
        msgs[static_cast<std::size_t>(Kind::InvalidIdent)] = "Invalid identifier: {}";
        msgs[static_cast<std::size_t>(Kind::InvalidDecimalLit)] = "Invalid decimal literal: {}";
        msgs[static_cast<std::size_t>(Kind::UnclosedMultiLineComment)]
            = "Unclosed multi-line comment: {}";

        // PP diagnositc kinds
        msgs[static_cast<std::size_t>(Kind::InvalidPreprocessorDirective)]
            = "Invalid preprocessor directive: {}";

        return msgs;
    }();

    inline static const auto mapKindToSeverity = []()
    {
        std::unordered_map<Kind, Severity> map;
        map[Kind::InvalidIdent] = Severity::Error;
        map[Kind::InvalidDecimalLit] = Severity::Error;
        map[Kind::UnclosedMultiLineComment] = Severity::Fatal;

        // PP diagnostic kinds
        map[Kind::InvalidPreprocessorDirective] = Severity::Error;

        return map;
    }();
};

///////////////////////////////////////////////////////////////////////////////////////////
/// ParserDiagnostic
///////////////////////////////////////////////////////////////////////////////////////////
class ParserDiagnostic : public Diagnostic
{
public:
    enum class Kind
    {
        None
    };

    ParserDiagnostic(Source::Location loc, std::string msg, Severity sev = Severity::Error);

    static std::string formatMsg(Kind diagnosticKind, const std::string& msg);
    static Severity getSeverity(Kind diagnosticKind);
};

///////////////////////////////////////////////////////////////////////////////////////////
/// SemanticDiagnostic
///////////////////////////////////////////////////////////////////////////////////////////
class SemanticDiagnostic : public Diagnostic
{
public:
    enum class Kind
    {
        None
    };

    SemanticDiagnostic(Source::Location loc, std::string msg, Severity sev = Severity::Error);

    static std::string formatMsg(Kind diagnosticKind, const std::string& msg);
    static Severity getSeverity(Kind diagnosticKind);
};

///////////////////////////////////////////////////////////////////////////////////////////
/// DiagnosticEngine
///////////////////////////////////////////////////////////////////////////////////////////
class DiagnosticEngine
{
public:
    static constexpr U32 defaultMaxErrorCount = 20;
    explicit DiagnosticEngine(U32 maxErrorCount = defaultMaxErrorCount);

    void handle(LexerDiagnostic::Kind diagnosticKind,
                U32 srcOffset,
                const std::optional<std::string>& optMsg = std::nullopt);
    void handle(ParserDiagnostic::Kind diagnosticKind,
                U32 srcOffset,
                const std::optional<std::string>& optMsg = std::nullopt);
    void handle(SemanticDiagnostic::Kind diagnosticKind,
                U32 srcOffset,
                const std::optional<std::string>& optMsg = std::nullopt);

    void emit(std::ostream& out = std::cout);

private:
    bool emitLexerDiagnostics(std::ostream& out = std::cerr);
    bool emitParserDiagnostics(std::ostream& out = std::cerr);
    bool emitSemanticDiagnostics(std::ostream& out = std::cerr);

    /// @brief Emits diagnostic messages to a given output stream.
    /// @param mapSeverityToDiagnostics
    /// @param out the output stream for the diagnostic messages.
    /// @return true if there is a diagnostic with a severity of at least `Error`, false
    /// otherwise.
    template<typename D>
    bool emitDiagnostics(
        const std::unordered_map<Diagnostic::Severity, std::vector<D>>& mapSeverityToDiagnostics,
        std::ostream& out = std::cerr)
    {
        static_assert(std::is_base_of_v<Diagnostic, D>);
        bool hasError{ false };
        if (const auto itWarnings = mapSeverityToDiagnostics.find(Diagnostic::Severity::Warning);
            itWarnings != mapSeverityToDiagnostics.end())
        {
            for (const auto& warning : itWarnings->second)
            {
                // TODO: Add some detailed information for better diagnostics, buddy. Otherwise, no
                //       one's gonna use your compiler. But I'm not building it for others.
                out << warning.location() << " warning: " << warning.msg() << "\n";
            }
        }
        if (const auto itErrors = mapSeverityToDiagnostics.find(Diagnostic::Severity::Error);
            itErrors != mapSeverityToDiagnostics.end())
        {
            hasError = true;
            for (const auto& error : itErrors->second)
            {
                // TODO: Add some detailed information for better diagnostics, buddy. Otherwise, no
                //       one's gonna use your compiler. But I'm not building it for others.
                out << error.location() << " error: " << error.msg() << "\n";
            }
        }
        if (const auto itFatals = mapSeverityToDiagnostics.find(Diagnostic::Severity::Fatal);
            itFatals != mapSeverityToDiagnostics.end())
        {
            hasError = true;
            VLT_ASSERT(
                itFatals->second.size() <= 1,
                "There should be only 1 fatal error because a presence of a fatal error should "
                "signal compilation termination.");
            for (const auto& fatal : itFatals->second)
            {
                // TODO: Add some detailed information for better diagnostics, buddy. Otherwise, no
                //       one's gonna use your compiler. But I'm not building it for others.
                out << fatal.location() << " fatal: " << fatal.msg() << "\n";
            }
        }

        return hasError;
    }

    std::shared_ptr<Source> m_src;
    U32 m_maxErrorCount = 0;
    std::unordered_map<Diagnostic::Severity, std::vector<LexerDiagnostic>>
        m_mapSeverityToLexerDiagnostics;
    std::unordered_map<Diagnostic::Severity, std::vector<ParserDiagnostic>>
        m_mapSeverityToParserDiagnostics;
    std::unordered_map<Diagnostic::Severity, std::vector<SemanticDiagnostic>>
        m_mapSeverityToSemanticDiagnostics;
};

} // namespace vlt

#endif // BASE_INCLUDE_BASE_diagnostics_H
