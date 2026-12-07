#pragma once

#include <string_view>

// Every kind of token the lexer can produce
// The underlying type is int, as required: each name is just a number
// (Identifier = 0, Keyword = 1, ...), but the code reads better with names
enum class TokenType : int {
    // -- regular tokens --
    Identifier,
    Keyword,
    IntConstant,
    FloatConstant,
    CharConstant,
    StringConstant,
    Operator,
    Separator,

    EndOfFile,

    // -- errors
    ErrUnexpectedChar,
    ErrUnterminatedString,
    ErrUnterminatedChar,
    ErrUnterminatedComment,
    ErrMalformedToken,

};

struct Token {
    TokenType type;

    // NOT a string: an index into a table owned by the lexer
    //  - Keyword       -> index in the keyword table
    //  - other regular -> index in the string table (distinct lexemes)
    //  - EndOfFile     -> -1 (unused)
    //  - errors        -> offset in the file (0-based) of the offending character
    int value;

    int value;

    // Where the token starts in the source file (1-based), for readable messages
    int line;
    int column;    
};

// True for the error token types
constexpr bool isError(TokenType t) {
    return t >= TokenType::ErrUnexpectedChar;
}

// Human-readable name of a token type, used when writing the output file
constexpr std::string_view tokenTypeName(TokenType t) {
    switch(t) {
        case TokenType::Identifier:             return "identifier";
        case TokenType::Keyword:                return "keyword";
        case TokenType::IntConstant:            return "int constant";
        case TokenType::FloatConstant:          return "float constant";
        case TokenType::CharConstant:           return "char constant";
        case TokenType::StringConstant:         return "string constant";
        case TokenType::Operator:               return "operator";
        case TokenType::Separator:              return "separator";
        case TokenType::EndOfFile:              return "end of file";
        case TokenType::ErrUnexpectedChar:      return "unexpected character";
        case TokenType::ErrUnterminatedString:  return "unterminated string";
        case TokenType::ErrUnterminatedChar:    return "unterminated char constant";
        case TokenType::ErrUnterminatedComment: return "unterminated comment";
        case TokenType::ErrMalformedToken:      return "malformed token";
    }
    return "?";
}
