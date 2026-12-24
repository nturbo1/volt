#ifndef FRONTEND__TOKEN_H
#define FRONTEND__TOKEN_H

#include "utils/vlt_int.h"

namespace vlt
{
enum class TokenKind
{
    None, // Sentinel
    Eof,
    Comment,
    Error, // indicate lexical/lexer error

    // Identifiers and basic type literals
    // (these tokens stand for classes of literals)
    Ident, // main
    IntLit, // 12345
    FloatLit, // 123.45
    CharLit, // 'a'
    StringLit, // "abc"

    // Punctuators
    punctuatorsBeg,
    puncLParen, // (
    puncLBrack, // [
    puncLBrace, // {

    puncRParen, // )
    puncRBrack, // ]
    puncRBrace, // }

    puncComma, // ,
    puncPeriod, // .
    puncColon, // :
    puncSemicolon, // ;
    puncEllipsis, // ...
    puncAsterisk, // *
    puncHash, // #
    punctuatorsEnd,

    // Operators and delimiters
    operatorsBeg,
    opAdd, // +
    opSub, // -
    opMul, // *
    opQuo, // /
    opRem, // %

    opAnd, // &
    opOr, // |
    opXor, // ^
    opShl, // <<
    opShr, // >>
    opAndNot, // &^

    opAddAssign, // +=
    opSubAssign, // -=
    opMulAssign, // *=
    opQuoAssign, // /=
    opRemAssign, // %=

    opAndAssign, // &=
    opOrAssign, // |=
    opXorAssign, // ^=
    opShlAssign, // <<=
    opShrAssign, // >>=
    opAndNotAssign, // &^=

    opLAnd, // &&
    opLOr, // ||
    opRArrow, // ->
    opInc, // ++
    opDec, // --

    opEql, // ==
    opLss, // <
    opGtr, // >
    opAssign, // =
    opNot, // !

    opNeq, // !=
    opLeq, // <=
    opGeq, // >=
    operatorsEnd,

    // keywords
    keywordsBeg,
    kwAuto,
    kwBreak,
    kwCase,
    kwChar,
    kwConst,
    kwContinue,
    kwDefault,
    kwDo,
    kwDouble,
    kwElse,
    kwEnum,
    kwExtern,
    kwFloat,
    kwFor,
    kwGoto,
    kwIf,
    kwInline,
    kwInt,
    kwLong,
    kwRegister,
    kwRestrict,
    kwReturn,
    kwShort,
    kwSigned,
    kwSizeof,
    kwStatic,
    kwStruct,
    kwSwitch,
    kwTypedef,
    kwUnion,
    kwUnsigned,
    kwVoid,
    kwVolatile,
    kwWhile,
    kw_Bool,
    kw_Complex,
    kw_Imaginary,
    keywordsEnd,
};

struct Token
{
    TokenKind kind;
    U32 offset; // offset to the file bytes stream
};

inline bool tokenKindIsKeyword(const TokenKind tk)
{
    return (TokenKind::keywordsBeg < tk) && (tk < TokenKind::keywordsEnd);
}

inline bool tokenKindIsPunctuator(const TokenKind tk)
{
    return (TokenKind::punctuatorsBeg < tk) && (tk < TokenKind::punctuatorsEnd);
}

inline bool tokenKindIsOperator(const TokenKind tk)
{
    return (TokenKind::operatorsBeg < tk) && (tk < TokenKind::operatorsEnd);
}
} // namespace vlt

#endif // FRONTEND__TOKEN_H
