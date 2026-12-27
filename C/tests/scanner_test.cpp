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

TEST(ScannerTest, shouldScanFloatsCorrectly)
{
    constexpr auto tokensSize{ 117 };
    constexpr char bytesString[]
        = "0.0 1.0 2.0 3.14 10.0 42.0 100.0 123.456 999.999 0. 1. 2. 3. 10. 42. 100. .0 .1 .2 .5 "
          ".9 .25 .125 .999 0e0 1e0 1e1 1e2 1e3 1e10 1e100 0E0 1E0 1E1 1E2 1E3 1E10 1E100 1e-1 "
          "1e-2 1e-3 1e-10 1e-100 1e+1 1e+2 1e+3 1e+10 1e+100 1E-1 1E-2 1E-3 1E-10 1E-100 1E+1 "
          "1E+2 1E+3 1E+10 1E+100 1.0e0 1.0e1 1.0e2 1.0e3 1.5e1 1.5e2 1.5e-1 1.5e-2 1.5e+1 1.5e+2 "
          "3.14159e0 3.14159e1 3.14159e-1 3.14159e+1 123.456e10 123.456e-10 123.456e+10 "
          "0.000001e10 0.000001e-10 1e1 2e2 3e3 4e4 5e5 10e1 100e2 1000e3 1e-1 10e-2 100e-3 1e+1 "
          "10e+2 100e+3 .0e0 .1e0 .5e0 .9e0 .1e1 .1e2 .1e3 .1e-1 .1e-2 .1e+1 .1e+2 .123456e10 "
          ".123456e-10 .123456e+10 0.e0 1.e0 2.e1 3.e2 4.e3 1.e-1 1.e-2 1.e+1 1.e+2 123.e10 "
          "123.e-10 123.e+10";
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
        EXPECT_EQ(tokenKind, TokenKind::FloatLit);
    }
}

TEST(ScannerTest, shouldScanFloatsWithSuffixesCorrectly)
{
    constexpr auto tokensSize{ 92 };
    constexpr char bytesString[]
        = "0.0f 1.0f 3.14f 123.456f 0.0F 1.0F 3.14F 123.456F 0.f 1.f 2.f 0.F 1.F 2.F .0f .1f .5f "
          ".0F .1F .5F 1e0f 1e1f 1e-1f 1e+1f 1.0e10f 1.0e-10f 1.0e+10f 1e0F 1e1F 1e-1F 1e+1F "
          "1.0e10F 1.0e-10F 1.0e+10F 0.0l 1.0l 3.14l 123.456l 0.0L 1.0L 3.14L 123.456L 0.l 1.l 2.l "
          "0.L 1.L 2.L .0l .1l .5l .0L .1L .5L 1e0l 1e1l 1e-1l 1e+1l 1.0e10l 1.0e-10l 1.0e+10l "
          "1e0L 1e1L 1e-1L 1e+1L 1.0e10L 1.0e-10L 1.0e+10L 10.f 10.F 10.l 10.L 10.0f 10.0F 10.0l "
          "10.0L .10f .10F .10l .10L 10e10f 10e10F 10e10l 10e10L 10.e10f 10.e10F 10.e10l 10.e10L "
          ".10e10f .10e10F .10e10l .10e10L";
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
        EXPECT_EQ(tokenKind, TokenKind::FloatLit);
    }
}

TEST(ScannerTest, shouldScanHexFloatsCorrectly)
{
    constexpr auto tokensSize{ 66 };
    constexpr char bytesString[]
        = "0x0p0 0x1p0 0x2p0 0xap0 0xFp0 0X0P0 0X1P0 0X2P0 0XAP0 0XFP0 0x1p1 0x1p2 0x1p3 0x1p4 "
          "0x1p8 0x1p10 0x1p16 0x1p32 0x1p-1 0x1p-2 0x1p-3 0x1p-8 0x1p-16 0x1p+1 0x1p+2 0x1p+3 "
          "0x1p+8 0x1p+16 0x0.0p0 0x1.0p0 0x1.1p0 0x1.2p0 0x1.8p0 0x1.ap0 0x1.fp0 0xA.Bp0 0xF.Fp0 "
          "0x1.0p1 0x1.0p2 0x1.0p-1 0x1.0p-2 0x1.0p+1 0x1.0p+2 0x1.8p1 0x1.8p2 0x1.8p-1 0x1.8p-2 "
          "0xAB.CDp10 0xAB.CDp-10 0xAB.CDp+10 0x1p0f 0x1p0F 0x1p0l 0x1p0L 0x1.0p0f 0x1.0p0F "
          "0x1.0p0l 0x1.0p0L 0x1.8p10f 0x1.8p10F 0x1.8p10l 0x1.8p10L 0x1.8p-10f 0x1.8p-10F "
          "0x1.8p-10l 0x1.8p-10L";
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
        EXPECT_EQ(tokenKind, TokenKind::FloatLit);
    }
}

TEST(ScannerTest, shouldScanHexaDecimalsCorrectly)
{
    constexpr auto tokensSize{ 42 };
    constexpr char bytesString[]
        = "0x0 0x1 0x2 0x9 0xa 0xb 0xc 0xd 0xe 0xf 0X0 0X1 0XA 0XB 0XC 0XD 0XE 0XF 0x10 0x1f 0x20 "
          "0x7f 0x80 0xff 0x100 0x123 0xabc 0xABC 0xdead 0xDEAD 0xdeadbeef 0xDEADBEEF 0x12345678 "
          "0xffffffff 0xFFFFFFFF 0x100000000 0x7fffffff 0x80000000 0x7fffffffffffffff "
          "0x8000000000000000 0xffffffffffffffff 0xFFFFFFFFFFFFFFFF ";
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

TEST(ScannerTest, shouldScanHexaDecimalsWithSuffixesCorrectly)
{
    constexpr auto tokensSize{ 22 };
    constexpr char bytesString[]
        = "0x0u 0x1u 0xffu 0xFFFFU 0xffl 0xFFL 0xffffll 0xFFFFLL 0xFFul 0xFFUL 0xFFlu 0xFFLU "
          "0xFFull 0xFFULL 0xFFllu 0xFFLLU 0x12345678u 0x12345678ul 0x12345678ull 0x12345678U "
          "0x12345678UL 0x12345678ULL ";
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

TEST(ScannerTest, shouldScanOctaDecimalsCorrectly)
{
    constexpr auto tokensSize{ 23 };
    constexpr char bytesString[]
        = "00 01 02 07 010 011 012 017 020 077 0100 0123 0177 0200 0377 0777 01000 01234 017777 "
          "077777 077777777 017777777777 07777777777 ";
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

TEST(ScannerTest, shouldScanOctaDecimalsWithSuffixesCorrectly)
{
    constexpr auto tokensSize{ 17 };
    constexpr char bytesString[] = "00u 07u 077u 0777u 07777U 077l 077L 077ll 077LL 077ul 077UL "
                                   "077lu 077LU 077ull 077ULL 077llu 077LLU ";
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