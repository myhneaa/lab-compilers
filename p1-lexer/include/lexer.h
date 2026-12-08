#pragma once

#include <cstddef>
#include <string>

#include "string_table.h"
#include "token.h"

// states of the DFA (diagram in docs/)
// (F) = final state, (n) = not final

enum class State {
    Start,

    // -- whitespace and comments: final, but produce no token --
    Whitespace,
    LineComment,
    BlockCommentEnd,

    // -- inside a block comment --
    BlockComment,
    BlockCommentStar,

    // -- identifiers (and keywords, decided later with the keyword table) --
    Identifier,

    // -- numbers --
    Zero,               // (F) int      "0"
    Int,                // (F) int      "123"
    HexPrefix,          // (n)          "0x"
    Hex,                // (F) int      "0x1a"
    Fraction,           // (F) float    "12." "12.5" ".5"
    ExpMark,            // (n)          "12e"
    ExpSign,            // (n)          "12e-"
    Exponent,           // (F) float    "12e-3"

    // -- char constant --
    CharOpen,           // (n) "'"
    CharEscape,         // (n) "'\"
    CharBody,           // (n) "'a"
    CharEnd,            // (F) "'a'"

    // -- string constant --
    StringBody,         // (n) "\"abc"
    StringEscape,       // (n)  "\"abc\"
    StringEnd,          // (F) "\"abc\""

    // -- operators: all final, except DotDot --
    Dot,                // "."
    DotDot,             // (n) ".."
    Plus, Minus, Star, Slash, Percent, Assign, Bang,
    Less, LessLess, Greater, GreaterGreater,
    Amp, Pipe, Caret,
    OperatorDone,       // an operator that cannot grow: "++", "+=", "->", "...", "~"

    // -- separators --
    Separator,          // (F) ( ) [ ] { } ; ,

    Stuck,              // no transition possible, the automaton is blocked
};

class Lexer {
public:
    // reads whole source file into memory, throws if it cannot be opened
    explicit Lexer(const std::string& path);

    // returns the next token of the file (EOF when nothing left)
    Token getToken();

    // text of a token: from the keyword table or from the string table
    const std::string& textOf(const Token& t) const;

private:
    // transition function: from state s, reading c, where do we go?
    static State next(State s, char c);

    static bool isFinal(State s);
    static bool isSkipped(State s);
    static TokenType typeOf(State s);
    static TokenType errorOf(State s);

    void advanceTo(std::size_t end);

    std::string src_;
    std::size_t pos_ = 0;
    int line_ = 1;
    int column_ = 1;

    StringTable strings_;
    StringTable keywords_;
};