#include "scanner.h"

#include "base/source.h"
#include "token.h"
#include "utils/vlt_assert.h"
#include "utils/vlt_int.h"
#include "utils/vlt_string.h"

#include <filesystem>
#include <utility>

namespace vlt
{
Scanner::Scanner(Source::File& srcFile, IdentTable& identTable, DiagnosticEngine& diagEngine)
    : m_srcFile(srcFile)
    , m_identTable(identTable)
    , m_diagEngine(diagEngine)
{
}

Token Scanner::scan()
{
    skipWhitespace();
    const auto offset = getGlobalSourceOffset(m_pos);
    char ch = peek();
    if (ch == -1)
        return { TokenKind::Eof, offset };
    if (isDecimalDigit(ch))
        return scanNumber();

    switch (ch)
    {
    case '(':
        advance();
        return { TokenKind::puncLParen, offset };

    case '[':
        advance();
        return { TokenKind::puncLBrack, offset };

    case '{':
        advance();
        return { TokenKind::puncLBrace, offset };

    case ')':
        advance();
        return { TokenKind::puncRParen, offset };

    case ']':
        advance();
        return { TokenKind::puncRBrack, offset };

    case '}':
        advance();
        return { TokenKind::puncRBrace, offset };

    case ',':
        advance();
        return { TokenKind::puncComma, offset };

    case '.':
    {
        advance();
        ch = peek();
        auto tokenKind = TokenKind::None;
        if (ch == '.')
        {
            advance();
            ch = peek();
            if (ch == '.')
            {
                advance();
                tokenKind = TokenKind::puncEllipsis;
            }
            else
            {
                m_diagEngine.handle(LexerDiagnostic::Kind::InvalidIdent, offset, "..");
                tokenKind = TokenKind::Ident;
            }
        }
        else
        {
            tokenKind = TokenKind::puncPeriod;
        }
        VLT_DASSERT(tokenKind != TokenKind::None);
        return { tokenKind, offset };
    }

    case ':':
        advance();
        return { TokenKind::puncColon, offset };

    case ';':
        advance();
        return { TokenKind::puncSemicolon, offset };

    case '*':
        advance();
        ch = peek();
        switch (ch)
        {
        case '=':
            advance();
            return { TokenKind::opMulAssign, offset };

        default:
            return { TokenKind::puncAsterisk, offset };
        }

    case '/':
        advance();
        ch = peek();
        switch (ch)
        {
        case '/':
            advance();
            return scanComment(false);

        case '*':
            advance();
            return scanComment(true);

        case '=':
            advance();
            return { TokenKind::opQuoAssign, offset };

        default:
            return { TokenKind::opQuo, offset };
        }

    case '+':
        advance();
        ch = peek();
        switch (ch)
        {
        case '+':
            advance();
            return { TokenKind::opInc, offset };

        case '=':
            advance();
            return { TokenKind::opAddAssign, offset };

        default:
            return { TokenKind::opAdd, offset };
        }

    case '-':
        advance();
        ch = peek();
        switch (ch)
        {
        case '-':
            advance();
            return { TokenKind::opDec, offset };

        case '=':
            advance();
            return { TokenKind::opSubAssign, offset };

        case '>':
            advance();
            return { TokenKind::opRArrow, offset };

        default:
            return { TokenKind::opSub, offset };
        }

    case '%':
        advance();
        ch = peek();
        switch (ch)
        {
        case '=':
            advance();
            return { TokenKind::opRemAssign, offset };

        default:
            return { TokenKind::opRem, offset };
        }

    case '&':
        advance();
        ch = peek();
        switch (ch)
        {
        case '^':
            advance();
            ch = peek();
            switch (ch)
            {
            case '=':
                advance();
                return { TokenKind::opAndNotAssign, offset };

            default:
                return { TokenKind::opAndNot, offset };
            }

        case '=':
            advance();
            return { TokenKind::opAndAssign, offset };

        case '&':
            advance();
            return { TokenKind::opLAnd, offset };

        default:
            return { TokenKind::opAnd, offset };
        }

    case '|':
        advance();
        ch = peek();
        switch (ch)
        {
        case '|':
            advance();
            return { TokenKind::opLOr, offset };

        case '=':
            advance();
            return { TokenKind::opOrAssign, offset };

        default:
            return { TokenKind::opOr, offset };
        }

    case '^':
        advance();
        ch = peek();
        switch (ch)
        {
        case '=':
            advance();
            return { TokenKind::opXorAssign, offset };

        default:
            return { TokenKind::opXor, offset };
        }

    case '<':
        advance();
        ch = peek();
        switch (ch)
        {
        case '=':
            advance();
            return { TokenKind::opLeq, offset };

        case '<':
            advance();
            ch = peek();
            switch (ch)
            {
            case '=':
                advance();
                return { TokenKind::opShlAssign, offset };

            default:
                return { TokenKind::opShl, offset };
            }

        default:
            return { TokenKind::opLss, offset };
        }

    case '>':
        advance();
        ch = peek();
        switch (ch)
        {
        case '=':
            advance();
            return { TokenKind::opGeq, offset };

        case '>':
            advance();
            ch = peek();
            switch (ch)
            {
            case '=':
                advance();
                return { TokenKind::opShrAssign, offset };

            default:
                return { TokenKind::opShr, offset };
            }

        default:
            return { TokenKind::opGtr, offset };
        }

    case '=':
        advance();
        ch = peek();
        switch (ch)
        {
        case '=':
            advance();
            return { TokenKind::opEql, offset };

        default:
            return { TokenKind::opAssign, offset };
        }

    case '!':
        advance();
        ch = peek();
        switch (ch)
        {
        case '=':
            advance();
            return { TokenKind::opNeq, offset };

        default:
            return { TokenKind::opNot, offset };
        }

    default:
        return scanIdentifier();
    }
}

char Scanner::peek() const
{
    return m_srcFile.bytes[m_pos];
}

char Scanner::peek2() const
{
    if (m_pos < m_srcFile.size - 1)
        return m_srcFile.bytes[m_pos + 1];

    return -1;
}

void Scanner::advance()
{
    if (m_pos < m_srcFile.size - 1)
    {
        U32 posIncrement{ 1 };
        if (isNewLineUnix(peek()))
        {
            posIncrement = 1;
            m_srcFile.lineOffsets.insert(m_pos + posIncrement);
        }
        if (isNewLineWindows(peek(), peek2()))
        {
            posIncrement = 2;
            m_srcFile.lineOffsets.insert(m_pos + posIncrement);
        }

        m_pos += posIncrement;
    }
}

U32 Scanner::getGlobalSourceOffset(const U32 localOffset) const
{
    return m_srcFile.startOffset + localOffset;
}

Token Scanner::scanIdentifier()
{
    const auto offset = getGlobalSourceOffset(m_pos);
    auto ch = peek();
    if (!isAlpha(ch) && ch != '_')
    {
        m_diagEngine.handle(LexerDiagnostic::Kind::InvalidIdent, offset);
        return { TokenKind::Ident, offset };
    }

    std::string ident;
    while (isAlphanumeric(ch) || ch == '_')
    {
        ident += ch;
        advance();
        ch = peek();
    }

    auto tokenKind{ TokenKind::None };
    // if the ident is a keyword
    if (const auto it = mapStringToKwToken.find(ident); it != mapStringToKwToken.end())
    {
        const auto kwToken = it->second;
        VLT_DASSERT(tokenKindIsKeyword(kwToken));
        tokenKind = kwToken;
    }
    else // ident is not a keyword
    {
        tokenKind = TokenKind::Ident;
    }

    VLT_DASSERT(tokenKind != TokenKind::None);
    return { tokenKind, offset };
}

Token Scanner::scanNumber()
{
    const auto offset = getGlobalSourceOffset(m_pos);
    switch (auto ch = peek())
    {
    case '0':
        advance();
        ch = peek();
        switch (ch)
        {
        case 'x':
        case 'X':
            advance();
            return scanHex();
        default:
            if (isOctalDigit(ch))
                return scanOctal();

            auto tokenKind = TokenKind::IntLit;
            if (isDecimalDigit(ch))
            {
                m_diagEngine.handle(LexerDiagnostic::Kind::InvalidDecimalLit,
                                    offset,
                                    "leading zeros are not permitted on decimal integer literals");
            }

            return { tokenKind, offset };
        }

    case '.':
        return scanFloat();

    default:
        if (isDecimalDigit(ch))
            return scanDecimal();

        VLT_ASSERT(false,
                   "You should've peeked a character before going with"
                   " scanning a number, buddy! It shouldn't have gotten here"
                   " at all. So, you probably FUCKED UP something somewhere...");
    }
}

Token Scanner::scanInt()
{
    VLT_ASSERT(false, "Not implemented yet :(");
}

Token Scanner::scanOctal()
{
    VLT_ASSERT(false, "Not implemented yet :(");
}

Token Scanner::scanHex()
{
    VLT_ASSERT(false, "Not implemented yet :(");
}

Token Scanner::scanDecimal()
{
    const auto offset = getGlobalSourceOffset(m_pos);
    auto ch = peek();
    if (!isDecimalDigit(ch))
        VLT_ASSERT(false,
                   "You should've peeked a character before going with"
                   " scanning a decimal, buddy! It shouldn't have gotten here"
                   " at all. So, you probably FUCKED UP something somewhere...");

    while (isDecimalDigit(ch))
    {
        advance();
        ch = peek();
    }

    return { TokenKind::IntLit, offset };
}

Token Scanner::scanFloat()
{
    VLT_ASSERT(false, "Not implemented yet :(");
}

Token Scanner::scanComment(const bool multiLine)
{
    const auto offset = getGlobalSourceOffset(m_pos);
    if (multiLine)
    {
        skipIf([](const char ch1, const char ch2) { return ch1 == '*' && ch2 == '/'; });
        if (peek() != '*')
        {
            m_diagEngine.handle(LexerDiagnostic::Kind::UnclosedMultiLineComment,
                                offset,
                                "expected '*/' at the end of the comment.");
        }
        else
        {
            advance(); // skip '*'
            VLT_ASSERT(peek() == '/',
                       "Multi-comment scanner MUST consume a '*' character unless it's immediately "
                       "followed by a '/' character, which would indicate the end of the "
                       "multi-line comment.");
            advance(); // skip '/'
        }
    }
    else
    {
        skipIf([](const char ch1, const char ch2)
               { return isNewLineUnix(ch1) || isNewLineWindows(ch1, ch2); });
    }

    return { TokenKind::Comment, offset };
}

void Scanner::skipWhitespace()
{
    skipIf(isWhitespace);
}

void Scanner::recover(const LexerDiagnostic::Kind diagnosticKind, const TokenKind tokenKind)
{
    if (diagnosticKind == LexerDiagnostic::Kind::None)
        return;
    if (const auto severity = LexerDiagnostic::getSeverity(diagnosticKind);
        severity <= Diagnostic::Severity::Warning)
        // Diagnostics with severity of warning or less should not require recovery
        return;

    if (tokenKindIsKeyword(tokenKind))
        skipIf([](const char ch) { return isAlpha(ch); });
    else if (tokenKindIsOperator(tokenKind))
        skipIf(
            [](const char ch)
            {
                return !isAlphanumeric(ch)
                       && (ch != '{')
                       && (ch != '}')
                       && (ch != '(')
                       && (ch != ')')
                       && (ch != '[')
                       && (ch != ']')
                       && (ch != ';');
            });
    else if (tokenKindIsPunctuator(tokenKind))
        skipIf([](const char ch) { return !isAlphanumeric(ch) && !isWhitespace(ch); });
}

void Scanner::skipIf(const std::function<bool(char)>& predicate)
{
    for (auto ch = peek(); predicate(ch) && (ch >= 0 /*not EOF*/); ch = peek())
        advance();
}

void Scanner::skipIf(const std::function<bool(char, char)>& predicate)
{
    for (auto ch1 = peek(), ch2 = peek2(); predicate(ch1, ch2) && (ch1 >= 0 /*not EOF*/);
         ch1 = peek(), ch2 = peek2())
        advance();
}

bool isAlpha(const char ch)
{
    return ('a' <= ch && ch <= 'z') || ('A' <= ch && ch <= 'Z');
}

bool isAlphanumeric(const char ch)
{
    return isAlpha(ch) || isDecimalDigit(ch);
}

bool isWhitespace(const char ch)
{
    return ch == ' ' || ch == '\n' || ch == '\t' || ch == '\v' || ch == '\f' || ch == '\r';
}

bool isDecimalDigit(const char ch)
{
    return '0' <= ch && ch <= '9';
}

bool isOctalDigit(const char ch)
{
    return '0' <= ch && ch <= '7';
}

bool isNewLineUnix(const char ch)
{
    return ch == '\n';
}

bool isNewLineWindows(const char ch1, const char ch2)
{
    if (ch1 == '\r' && ch2 == '\n')
        return true;

    return false;
}
} // namespace vlt