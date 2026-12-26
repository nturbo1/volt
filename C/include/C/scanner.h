#ifndef C_scanner_H
#define C_scanner_H

#include "base/diagnostics.h"
#include "base/source.h"
#include "base/symbolTable.h"
#include "token.h"
#include "utils/vlt_assert.h"
#include "utils/vlt_int.h"
#include "utils/vlt_string.h"

#include <functional>
#include <string_view>
#include <unordered_map>

namespace vlt
{
using IdentHandler = std::function<void(std::string_view ident)>;
using NewLineHandler = std::function<void(U32 lineStartOffset)>;

struct DiagnosticHandler
{
    void operator()(LexerDiagnostic::Kind diagnosticKind,
                    U32 localOffset,
                    const std::optional<std::string>& optMsg = std::nullopt) const;

    std::function<
        void(LexerDiagnostic::Kind diagnosticKind, U32 localOffset, const std::string& msg)>
        fn;
};

class Scanner
{
public:
    Scanner(std::span<const char> bytes,
            const NewLineHandler& newLineHandler,
            const IdentHandler& identHandler,
            const DiagnosticHandler& diagHandler);

    std::pair<TokenKind, U32> scan();

private:
    [[nodiscard]] char peek() const;
    [[nodiscard]] char peek2() const;
    void advance();

    std::pair<TokenKind, U32 /*local offset*/> scanIdentifier();
    std::pair<TokenKind, U32 /*local offset*/> scanInt();
    std::pair<TokenKind, U32 /*local offset*/> scanNumber();
    std::pair<TokenKind, U32 /*local offset*/> scanOctal();
    std::pair<TokenKind, U32 /*local offset*/> scanHex();
    std::pair<TokenKind, U32 /*local offset*/> scanDecimal();
    std::pair<TokenKind, U32 /*local offset*/> scanFloat();
    std::pair<TokenKind, U32 /*local offset*/> scanComment(bool multiLine);
    void skipWhitespace();
    void skipIf(const std::function<bool(char)>& predicate);
    void skipIf(const std::function<bool(char, char)>& predicate);

    void recover(LexerDiagnostic::Kind diagnosticKind, TokenKind tokenKind);

    const std::span<const char> m_bytes;
    const NewLineHandler& m_handleNewLine;
    const IdentHandler& m_handleIdent;
    const DiagnosticHandler& m_handleDiagnostic;
    /// @brief Represents current character byte position.
    /// @note You should use the `peek()`, `advance()` functions to traverse through the bytes
    ///       source instead of directly manipulating the position.
    U32 m_pos = 0;
};

bool isAlpha(char ch);
bool isAlphanumeric(char ch);
bool isWhitespace(char ch);
bool isDecimalDigit(char ch);
bool isOctalDigit(char ch);
bool isNewLineUnix(char ch);
bool isNewLineWindows(char ch1, char ch2);

/////////////////////////////////////////////////////////////////////////////////
/// Keyword token tables
/////////////////////////////////////////////////////////////////////////////////
static const auto mapKwTokenToString = []()
{
    std::unordered_map<TokenKind, std::string> map;

    map[TokenKind::kwAuto] = "auto";
    map[TokenKind::kwBreak] = "break";
    map[TokenKind::kwCase] = "case";
    map[TokenKind::kwChar] = "char";
    map[TokenKind::kwConst] = "const";
    map[TokenKind::kwContinue] = "continue";
    map[TokenKind::kwDefault] = "default";
    map[TokenKind::kwDo] = "do";
    map[TokenKind::kwDouble] = "double";
    map[TokenKind::kwElse] = "else";
    map[TokenKind::kwEnum] = "enum";
    map[TokenKind::kwExtern] = "extern";
    map[TokenKind::kwFloat] = "float";
    map[TokenKind::kwFor] = "for";
    map[TokenKind::kwGoto] = "goto";
    map[TokenKind::kwIf] = "if";
    map[TokenKind::kwInline] = "inline";
    map[TokenKind::kwInt] = "int";
    map[TokenKind::kwLong] = "long";
    map[TokenKind::kwRegister] = "register";
    map[TokenKind::kwRestrict] = "restrict";
    map[TokenKind::kwReturn] = "return";
    map[TokenKind::kwShort] = "short";
    map[TokenKind::kwSigned] = "signed";
    map[TokenKind::kwSizeof] = "sizeof";
    map[TokenKind::kwStatic] = "static";
    map[TokenKind::kwStruct] = "struct";
    map[TokenKind::kwSwitch] = "switch";
    map[TokenKind::kwTypedef] = "typedef";
    map[TokenKind::kwUnion] = "union";
    map[TokenKind::kwUnsigned] = "unsigned";
    map[TokenKind::kwVoid] = "void";
    map[TokenKind::kwVolatile] = "volatile";
    map[TokenKind::kwWhile] = "while";
    map[TokenKind::kw_Bool] = "_Bool";
    map[TokenKind::kw_Complex] = "_Complex";
    map[TokenKind::kw_Imaginary] = "_Imaginary";

    return map;
}();

static const auto mapStringToKwToken = []()
{
    std::unordered_map<std::string, TokenKind> map;
    const auto insertToMap = [&map](const TokenKind tok)
    {
        const auto it = mapKwTokenToString.find(tok);
        VLT_ASSERT(it != mapKwTokenToString.end());
        map[it->second] = tok;
    };

    insertToMap(TokenKind::kwAuto);
    insertToMap(TokenKind::kwBreak);
    insertToMap(TokenKind::kwCase);
    insertToMap(TokenKind::kwChar);
    insertToMap(TokenKind::kwConst);
    insertToMap(TokenKind::kwContinue);
    insertToMap(TokenKind::kwDefault);
    insertToMap(TokenKind::kwDo);
    insertToMap(TokenKind::kwDouble);
    insertToMap(TokenKind::kwElse);
    insertToMap(TokenKind::kwEnum);
    insertToMap(TokenKind::kwExtern);
    insertToMap(TokenKind::kwFloat);
    insertToMap(TokenKind::kwFor);
    insertToMap(TokenKind::kwGoto);
    insertToMap(TokenKind::kwIf);
    insertToMap(TokenKind::kwInline);
    insertToMap(TokenKind::kwInt);
    insertToMap(TokenKind::kwLong);
    insertToMap(TokenKind::kwRegister);
    insertToMap(TokenKind::kwRestrict);
    insertToMap(TokenKind::kwReturn);
    insertToMap(TokenKind::kwShort);
    insertToMap(TokenKind::kwSigned);
    insertToMap(TokenKind::kwSizeof);
    insertToMap(TokenKind::kwStatic);
    insertToMap(TokenKind::kwStruct);
    insertToMap(TokenKind::kwSwitch);
    insertToMap(TokenKind::kwTypedef);
    insertToMap(TokenKind::kwUnion);
    insertToMap(TokenKind::kwUnsigned);
    insertToMap(TokenKind::kwVoid);
    insertToMap(TokenKind::kwVolatile);
    insertToMap(TokenKind::kwWhile);
    insertToMap(TokenKind::kw_Bool);
    insertToMap(TokenKind::kw_Complex);
    insertToMap(TokenKind::kw_Imaginary);

    return map;
}();

/////////////////////////////////////////////////////////////////////////////////
/// Operator token tables
/////////////////////////////////////////////////////////////////////////////////
static const auto mapOpTokenToString = []()
{
    std::unordered_map<TokenKind, std::string> map;

    map.emplace(TokenKind::opAdd, "+");
    map.emplace(TokenKind::opSub, "-");
    map.emplace(TokenKind::opMul, "*");
    map.emplace(TokenKind::opQuo, "/");
    map.emplace(TokenKind::opRem, "%");
    map.emplace(TokenKind::opAnd, "&");
    map.emplace(TokenKind::opOr, "|");
    map.emplace(TokenKind::opXor, "^");
    map.emplace(TokenKind::opShl, ">>");
    map.emplace(TokenKind::opShr, "&^");
    map.emplace(TokenKind::opAndNot, "+=");
    map.emplace(TokenKind::opAddAssign, "-=");
    map.emplace(TokenKind::opSubAssign, "*=");
    map.emplace(TokenKind::opMulAssign, "/=");
    map.emplace(TokenKind::opQuoAssign, "%=");
    map.emplace(TokenKind::opRemAssign, "&=");
    map.emplace(TokenKind::opAndAssign, "|=");
    map.emplace(TokenKind::opOrAssign, "^=");
    map.emplace(TokenKind::opXorAssign, "<<=");
    map.emplace(TokenKind::opShlAssign, ">>=");
    map.emplace(TokenKind::opShrAssign, "&^=");
    map.emplace(TokenKind::opAndNotAssign, "&&");
    map.emplace(TokenKind::opLAnd, "||");
    map.emplace(TokenKind::opLOr, "->");
    map.emplace(TokenKind::opRArrow, "++");
    map.emplace(TokenKind::opInc, "--");
    map.emplace(TokenKind::opDec, "==");
    map.emplace(TokenKind::opEql, "<");
    map.emplace(TokenKind::opLss, "<");
    map.emplace(TokenKind::opGtr, ">");
    map.emplace(TokenKind::opAssign, "=");
    map.emplace(TokenKind::opNot, "!");
    map.emplace(TokenKind::opNeq, "!=");
    map.emplace(TokenKind::opLeq, "<=");
    map.emplace(TokenKind::opGeq, ">=");

    return map;
}();

static const auto mapStringToOpToken = []()
{
    std::unordered_map<std::string, TokenKind> map;
    const auto insertToMap = [&map](const TokenKind tok)
    {
        const auto it = mapOpTokenToString.find(tok);
        VLT_ASSERT(it != mapOpTokenToString.end());
        map.emplace(it->second, tok);
    };

    insertToMap(TokenKind::opAdd);
    insertToMap(TokenKind::opSub);
    insertToMap(TokenKind::opMul);
    insertToMap(TokenKind::opQuo);
    insertToMap(TokenKind::opRem);
    insertToMap(TokenKind::opAnd);
    insertToMap(TokenKind::opOr);
    insertToMap(TokenKind::opXor);
    insertToMap(TokenKind::opShl);
    insertToMap(TokenKind::opShr);
    insertToMap(TokenKind::opAndNot);
    insertToMap(TokenKind::opAddAssign);
    insertToMap(TokenKind::opSubAssign);
    insertToMap(TokenKind::opMulAssign);
    insertToMap(TokenKind::opQuoAssign);
    insertToMap(TokenKind::opRemAssign);
    insertToMap(TokenKind::opAndAssign);
    insertToMap(TokenKind::opOrAssign);
    insertToMap(TokenKind::opXorAssign);
    insertToMap(TokenKind::opShlAssign);
    insertToMap(TokenKind::opShrAssign);
    insertToMap(TokenKind::opAndNotAssign);
    insertToMap(TokenKind::opLAnd);
    insertToMap(TokenKind::opLOr);
    insertToMap(TokenKind::opRArrow);
    insertToMap(TokenKind::opInc);
    insertToMap(TokenKind::opDec);
    insertToMap(TokenKind::opEql);
    insertToMap(TokenKind::opLss);
    insertToMap(TokenKind::opGtr);
    insertToMap(TokenKind::opAssign);
    insertToMap(TokenKind::opNot);
    insertToMap(TokenKind::opNeq);
    insertToMap(TokenKind::opLeq);
    insertToMap(TokenKind::opGeq);

    return map;
}();

/////////////////////////////////////////////////////////////////////////////////
/// Punctuator token tables
/////////////////////////////////////////////////////////////////////////////////
static const auto mapPuncTokenToString = []()
{
    std::unordered_map<TokenKind, std::string> map;

    map.emplace(TokenKind::puncLParen, "(");
    map.emplace(TokenKind::puncLBrack, "[");
    map.emplace(TokenKind::puncLBrace, "{");
    map.emplace(TokenKind::puncRParen, ")");
    map.emplace(TokenKind::puncRBrack, "]");
    map.emplace(TokenKind::puncRBrace, "}");
    map.emplace(TokenKind::puncComma, ",");
    map.emplace(TokenKind::puncPeriod, ".");
    map.emplace(TokenKind::puncColon, ":");
    map.emplace(TokenKind::puncSemicolon, ";");
    map.emplace(TokenKind::puncEllipsis, "...");
    map.emplace(TokenKind::puncAsterisk, "*");

    return map;
}();

static const auto mapStringToPuncToken = []()
{
    std::unordered_map<std::string, TokenKind> map;
    const auto insertToMap = [&map](const TokenKind tok)
    {
        const auto it = mapPuncTokenToString.find(tok);
        VLT_ASSERT(it != mapPuncTokenToString.end());
        map.emplace(it->second, tok);
    };

    insertToMap(TokenKind::puncLParen);
    insertToMap(TokenKind::puncLBrack);
    insertToMap(TokenKind::puncLBrace);
    insertToMap(TokenKind::puncRParen);
    insertToMap(TokenKind::puncRBrack);
    insertToMap(TokenKind::puncRBrace);
    insertToMap(TokenKind::puncComma);
    insertToMap(TokenKind::puncPeriod);
    insertToMap(TokenKind::puncColon);
    insertToMap(TokenKind::puncSemicolon);
    insertToMap(TokenKind::puncEllipsis);
    insertToMap(TokenKind::puncAsterisk);

    return map;
}();
} // namespace vlt

#endif // C_scanner_H
