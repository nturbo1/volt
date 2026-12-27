#include "C/scanner.h"
#include "C/token.h"
#include "gtest/gtest.h"

#include <array>
#include <cstring>
#include <filesystem>
#include <span>

using namespace vlt;

TEST(ScannerTest, shouldScanKeywordsCorrectly)
{
    constexpr std::array allKwTokenKinds{
        TokenKind::kwConst,    TokenKind::kwIf,         TokenKind::kwElse,   TokenKind::kwFor,
        TokenKind::kwBreak,    TokenKind::kwContinue,   TokenKind::kwGoto,   TokenKind::kwReturn,
        TokenKind::kwStruct,   TokenKind::kwUnion,      TokenKind::kwEnum,   TokenKind::kwSwitch,
        TokenKind::kwCase,     TokenKind::kwDefault,    TokenKind::kwWhile,  TokenKind::kwDo,
        TokenKind::kwVoid,     TokenKind::kwStatic,     TokenKind::kwExtern, TokenKind::kwRegister,
        TokenKind::kwSigned,   TokenKind::kwUnsigned,   TokenKind::kwSizeof, TokenKind::kwTypedef,
        TokenKind::kwVolatile, TokenKind::kwAuto,       TokenKind::kwInline, TokenKind::kwRestrict,
        TokenKind::kw_Complex, TokenKind::kw_Imaginary, TokenKind::kw_Bool,  TokenKind::kwChar,
        TokenKind::kwShort,    TokenKind::kwInt,        TokenKind::kwLong,   TokenKind::kwFloat,
        TokenKind::kwDouble
    };
    constexpr auto bytesSize = 239; // exclude the null-terminator
    constexpr std::span bytes(
        "const if else for break continue goto return struct union enum switch case default "
        "while do void static extern register signed unsigned sizeof typedef volatile auto "
        "inline restrict _Complex _Imaginary _Bool char short int long float double",
        bytesSize);

    // GIVEN
    const NewLineHandler mockNewLineHandler = [](U32) { };
    const IdentHandler mockIdentHandler = [](std::string_view) { };
    const DiagnosticHandler mockDiagnosticHandler
        = { [](LexerDiagnostic::Kind, U32, const std::optional<std::string>&) { } };
    Scanner scanner(bytes, mockNewLineHandler, mockIdentHandler, mockDiagnosticHandler);

    for (U32 iToken{}; iToken < allKwTokenKinds.size(); iToken++)
    {
        const auto [actualTokenKind, offset] = scanner.scan();
        const auto expectedTokenKind = allKwTokenKinds[iToken];
        EXPECT_EQ(actualTokenKind, expectedTokenKind);
    }

    // Test the end of the file
    const auto [tokenKind, offset] = scanner.scan();
    EXPECT_EQ(tokenKind, TokenKind::Eof);
}

TEST(ScannerTest, shouldScanOperatorsCorrectly)
{
    constexpr std::array allOpTokenKinds{
        TokenKind::opAdd,
        TokenKind::opSub,
        TokenKind::puncAsterisk /*Scanner doesn't have enough context to decipher whether the token
                                   is an asterisk or a multiplication operator, so it takes a more
                                   general token kind, which is an asterisk*/
        ,
        TokenKind::opQuo,
        TokenKind::opRem,
        TokenKind::opAnd,
        TokenKind::opOr,
        TokenKind::opXor,
        TokenKind::opShl,
        TokenKind::opShr,
        TokenKind::opAndNot,
        TokenKind::opAddAssign,
        TokenKind::opSubAssign,
        TokenKind::opMulAssign,
        TokenKind::opQuoAssign,
        TokenKind::opRemAssign,
        TokenKind::opAndAssign,
        TokenKind::opOrAssign,
        TokenKind::opXorAssign,
        TokenKind::opShlAssign,
        TokenKind::opShrAssign,
        TokenKind::opAndNotAssign,
        TokenKind::opLAnd,
        TokenKind::opLOr,
        TokenKind::opRArrow,
        TokenKind::opInc,
        TokenKind::opDec,
        TokenKind::opEql,
        TokenKind::opLss,
        TokenKind::opGtr,
        TokenKind::opAssign,
        TokenKind::opNot,
        TokenKind::opNeq,
        TokenKind::opLeq,
        TokenKind::opGeq,
    };
    constexpr auto bytesSize = 106; // exclude the null-terminator
    constexpr std::span bytes("+ -  *  /  %  &  |  ^  << >> &^ += -= *= /= %= &= |= ^= <<= >>= &^= "
                              "&& || -> ++ -- == <  >  =  !  != <= >=",
                              bytesSize);

    // GIVEN
    const NewLineHandler mockNewLineHandler = [](U32) { };
    const IdentHandler mockIdentHandler = [](std::string_view) { };
    const DiagnosticHandler mockDiagnosticHandler
        = { [](LexerDiagnostic::Kind, U32, const std::optional<std::string>&) { } };
    Scanner scanner(bytes, mockNewLineHandler, mockIdentHandler, mockDiagnosticHandler);

    for (U32 iToken{}; iToken < allOpTokenKinds.size(); iToken++)
    {
        const auto [actualTokenKind, offset] = scanner.scan();
        const auto expectedTokenKind = allOpTokenKinds[iToken];
        EXPECT_EQ(actualTokenKind, expectedTokenKind);
    }

    // Test the end of the file
    const auto [tokenKind, offset] = scanner.scan();
    EXPECT_EQ(tokenKind, TokenKind::Eof);
}

TEST(ScannerTest, shouldScanPunctuatorsCorrectly)
{
    constexpr std::array allPuncTokenKinds{
        TokenKind::puncLParen,    TokenKind::puncLBrack,   TokenKind::puncLBrace,
        TokenKind::puncRParen,    TokenKind::puncRBrack,   TokenKind::puncRBrace,
        TokenKind::puncComma,     TokenKind::puncPeriod,   TokenKind::puncColon,
        TokenKind::puncSemicolon, TokenKind::puncEllipsis, TokenKind::puncAsterisk,
        TokenKind::puncHash,
    };
    constexpr auto bytesSize = 27; // exclude the null-terminator
    constexpr std::span bytes("( [ { ) ] } , . : ; ... * #", bytesSize);

    // GIVEN
    const NewLineHandler mockNewLineHandler = [](U32) { };
    const IdentHandler mockIdentHandler = [](std::string_view) { };
    const DiagnosticHandler mockDiagnosticHandler
        = { [](LexerDiagnostic::Kind, U32, const std::optional<std::string>&) { } };
    Scanner scanner(bytes, mockNewLineHandler, mockIdentHandler, mockDiagnosticHandler);

    for (U32 iToken{}; iToken < allPuncTokenKinds.size(); iToken++)
    {
        const auto [actualTokenKind, offset] = scanner.scan();
        const auto expectedTokenKind = allPuncTokenKinds[iToken];
        if (actualTokenKind != expectedTokenKind)
            std::cout
                << "actualTokenKind: "
                << static_cast<int>(actualTokenKind)
                << "\nexpectedTokenKind: "
                << static_cast<int>(expectedTokenKind)
                << "\niToken: "
                << iToken
                << std::endl;
        EXPECT_EQ(actualTokenKind, expectedTokenKind);
    }

    // Test the end of the file
    const auto [tokenKind, offset] = scanner.scan();
    EXPECT_EQ(tokenKind, TokenKind::Eof);
}

TEST(ScannerTest, shouldScanCommentsSuccessfully)
{
    constexpr auto commentsSize{ 6 };
    constexpr char bytesString[]
        = "// a simple single line comment" // 1
          "\n// another simple single line comment" // 2
          "                       // a single line comment preceded by whitespace" // 3
          "\n/* a simple multi-line comment */" // 3
          "\n/* another simple multi-line comment */" // 4
          "\n             /* a multi-line comment preceded by whitespace */" // 5
          "\n\n\n\n\n\n\n\n\n"
          "\n/*The silver lantern flickered against the sudden autumn wind." // 6
          "\nForty-two wooden crates sat stacked near the edge of the quiet harbor."
          "\nA stray cat paused on the cobblestone wall before disappearing into the fog."
          "\nSomeone left an open notebook beside a half-empty cup of espresso."
          "\nDistant thunder rolled across the valley just as the streetlights clicked on."
          "\n*/";
    const std::span bytes(bytesString, std::strlen(bytesString));

    // GIVEN
    const NewLineHandler mockNewLineHandler = [](U32) { };
    const IdentHandler mockIdentHandler = [](std::string_view) { };
    const DiagnosticHandler mockDiagnosticHandler
        = { [](LexerDiagnostic::Kind, U32, const std::optional<std::string>&) { } };
    Scanner scanner(bytes, mockNewLineHandler, mockIdentHandler, mockDiagnosticHandler);

    for (U32 iToken{}; iToken < commentsSize; iToken++)
    {
        const auto [tokenKind, offset] = scanner.scan();
        EXPECT_EQ(tokenKind, TokenKind::Comment);
    }
}

TEST(ScannerTest, shouldScanDecimalsCorrectly)
{
    constexpr auto tokensSize{ 24 };
    constexpr char bytesString[]
        = "0 1 2 9 10 42 99 100 123 255 256 512 999 1000 12345 123456 999999 1000000 2147483647 "
          "2147483648 4294967295 4294967296 9223372036854775 1844674407370955";
    const std::span bytes(bytesString, std::strlen(bytesString));

    // GIVEN
    const NewLineHandler mockNewLineHandler = [](U32) { };
    const IdentHandler mockIdentHandler = [](std::string_view) { };
    const DiagnosticHandler mockDiagnosticHandler
        = { [](LexerDiagnostic::Kind, U32, const std::optional<std::string>&) { } };
    Scanner scanner(bytes, mockNewLineHandler, mockIdentHandler, mockDiagnosticHandler);

    for (U32 iToken{}; iToken < tokensSize; iToken++)
    {
        const auto [tokenKind, offset] = scanner.scan();
        EXPECT_EQ(tokenKind, TokenKind::IntLit);
    }
}

TEST(ScannerTest, shouldScanDecimalsWithSuffixesCorrectly)
{
    constexpr auto tokensSize{ 56 };
    constexpr char bytesString[]
        = "0u 1u 42u 123456u 0U 1U 42U 123456U 0l 1l 42l 123456l 0L 1L 42L 123456L 0ul 1ul 42ul "
          "123456ul 0UL 1UL 42UL 123456UL 0lu 1lu 42lu 123456lu 0LU 1LU 42LU 123456LU 0ll 1ll 42ll "
          "123456ll 0LL 1LL 42LL 123456LL 0ull 1ull 42ull 123456ull 0ULL 1ULL 42ULL 123456ULL 0llu "
          "1llu 42llu 123456llu 0LLU 1LLU 42LLU 123456LLU";
    const std::span bytes(bytesString, std::strlen(bytesString));

    // GIVEN
    const NewLineHandler mockNewLineHandler = [](U32) { };
    const IdentHandler mockIdentHandler = [](std::string_view) { };
    const DiagnosticHandler mockDiagnosticHandler
        = { [](LexerDiagnostic::Kind, U32, const std::optional<std::string>&) { } };
    Scanner scanner(bytes, mockNewLineHandler, mockIdentHandler, mockDiagnosticHandler);

    for (U32 iToken{}; iToken < tokensSize; iToken++)
    {
        const auto [tokenKind, offset] = scanner.scan();
        EXPECT_EQ(tokenKind, TokenKind::IntLit);
    }
}