#include "lexer.h"

#include <cctype>
#include <fstream>
#include <iterator>
#include <stdexcept>

// all of the keywords of C
static const char* const kKeywords[] = {
    "auto", "break", "case", "char", "const", "continue", "default", "do",
    "double", "else", "enum", "extern", "float", "for", "goto", "if",
    "inline", "int", "long", "register", "restrict", "return", "short",
    "signed", "sizeof", "static", "struct", "switch", "typedef", "union",
    "unsigned", "void", "volatile", "while",
};

Lexer::Lexer(const std::string& path) {
    std::ifstream in(path, std::ios::binary);
    if (!in) {
        throw std::runtime_error("cannot open " + path);
    }

    // read the whole file, character by character, into src_
    src_.assign(std::istreambuf_iterator<char>(in),
                std::istreambuf_iterator<char>());

    for (const char* kw : kKeywords) {
        keywords_.add(kw);
    }
}

const std::string& Lexer::textOf(const Token& t) const {
    if (t.type == TokenType::Keyword) {
        return keywords_.get(t.value);
    }
    return strings_.get(t.value);
}

void Lexer::advanceTo(std::size_t end) {
    while (pos_ < end) {
        if (src_[pos_] == '\n') {
            ++line_;
            column_ = 1;
        } else {
            ++column_;
        }
        ++pos_;
    }
}

bool Lexer::isFinal(State s) {
    switch(s) {
        case State::Start:
        case State::BlockComment:
        case State::BlockCommentStar:
        case State::HexPrefix:
        case State::ExpMark:
        case State::ExpSign:
        case State::CharOpen:
        case State::CharEscape:
        case State::CharBody:
        case State::StringBody:
        case State::StringEscape:
        case State::DotDot:
        case State::Stuck:
            return false;
        default:
            return true;
    }
}

bool Lexer::isSkipped(State s) {
    return s == State::Whitespace || s == State::LineComment || s == State::BlockCommentEnd;
}

TokenType Lexer::typeOf(State s) {
    switch(s) {
        case State::Identifier: return TokenType::Identifier;
        case State::Zero:
        case State::Int:
        case State::Hex:        return TokenType::IntConstant;
        case State::Fraction:
        case State::Exponent:   return TokenType::FloatConstant;
        case State::CharEnd:    return TokenType::CharConstant;
        case State::StringEnd:  return TokenType::StringConstant;
        case State::Separator:  return TokenType::Separator;
        default:                return TokenType::Operator;
    }
}

TokenType Lexer::errorOf(State s) {
    switch(s) {
        case State::Start:              return TokenType::ErrUnexpectedChar;
        case State::BlockComment:
        case State::BlockCommentStar:   return TokenType::ErrUnterminatedComment;
        case State::StringBody:
        case State::StringEscape:       return TokenType::ErrUnterminatedString;
        case State::CharOpen:
        case State::CharEscape:
        case State::CharBody:           return TokenType::ErrUnterminatedChar;
        default:                        return TokenType::ErrMalformedToken;
    }
}

State Lexer::next(State s, char ch) {
    // the <cctype> functions(isdigit, isalpha...) need an unsigned char
    const unsigned char c = static_cast<unsigned char>(ch);

    switch(s) {
        case State::Start:
            if (std::isspace(c))                return State::Whitespace;
            if (std::isalpha(c) || c == '_')    return State::Identifier;
            if (c == '0')                       return State::Zero;
            if (std::isdigit(c))                return State::Int;
            switch (c) {
                case '\'':  return State::CharOpen;
                case '"':   return State::StringBody;
                case '.':   return State::Dot;
                case '+':   return State::Plus;
                case '-':   return State::Minus;
                case '*':   return State::Star;
                case '/':   return State::Slash;
                case '%':   return State::Percent;
                case '=':   return State::Assign;
                case '!':   return State::Bang;
                case '<':   return State::Less;
                case '>':   return State::Greater;
                case '&':   return State::Amp;
                case '|':   return State::Pipe;
                case '^':   return State::Caret;
                case '~': case '?': case ':':
                            return State::OperatorDone;
                case '(': case ')': case '[': case ']':
                case '{': case '}': case ';': case ',':
                            return State::Separator;
            }
            return State::Stuck;

        // -- whitespace and comments --
        case State::Whitespace:
            return std::isspace(c) ? State::Whitespace : State::Stuck;
        case State::LineComment:
            return c != '\n' ? State::LineComment : State::Stuck;
        case State::BlockComment:
            return c == '*' ? State::BlockCommentStar : State::BlockComment;
        case State::BlockCommentStar:
            if (c == '/') return State::BlockCommentEnd;
            if (c == '*') return State::BlockCommentStar;
            return State::BlockComment;

        // -- identifiers --
        case State::Identifier:
            return (std::isalnum(c) || c == '_') ? State::Identifier : State::Stuck;

        // -- numbers --
        case State::Zero:
            if (c == 'x' || c == 'X') return State::HexPrefix;
            [[fallthrough]];        // otherwise "0" behaves like "123"
        case State::Int:
            if (std::isdigit(c))        return State::Int;
            if (c == '.')               return State::Fraction;
            if (c == 'e' || c == 'E')   return State::ExpMark;
            return State::Stuck;
        case State::HexPrefix:
        case State::Hex:
            return std::isxdigit(c) ? State::Hex : State::Stuck;
        case State::Fraction:
            if (std::isdigit(c))        return State::Fraction;
            if (c == 'e' || c == 'E')   return State::ExpMark;
            return State::Stuck;
        case State::ExpMark:
            if (c == '+' || c == '-') return State::ExpSign;
            [[fallthrough]];        // otherwise behaves like ExpSign
        case State::ExpSign:
        case State::Exponent:
            return std::isdigit(c) ? State::Exponent : State::Stuck;

        // -- char constant --
        case State::CharOpen:
            if (c == '\\')              return State::CharEscape;
            if (c == '\'' || c == '\n') return State::Stuck;
            return State::CharBody;
        case State::CharEscape:
            return State::CharBody;
        case State::CharBody:
            return c == '\'' ? State::CharEnd : State::Stuck;

        // -- string constant --
        case State::StringBody:
            if (c == '"')   return State::StringEnd;
            if (c == '\\')  return State::StringEscape;
            return State::StringBody;
        case State::StringEscape:
            return State::StringBody;

        // -- operators --
        case State::Dot:
            if (std::isdigit(c))   return State::Fraction;
            if (c == '.')           return State::DotDot;
            return State::Stuck;
        case State::DotDot:
            return c == '.' ? State::OperatorDone : State::Stuck;
        case State::Plus:
            return (c == '+' || c == '=') ? State::OperatorDone : State::Stuck;
        case State::Minus:
            return (c == '-' || c == '=' || c == '>') ? State::OperatorDone : State::Stuck;
        case State::Slash:
            if (c == '/')   return State::LineComment;
            if (c == '*')   return State::BlockComment;
            [[fallthrough]];        // otherwise only "/=" is possible
        case State::Star:
        case State::Percent:
        case State::Assign:
        case State::Bang:
        case State::Caret:
        case State::LessLess:
        case State::GreaterGreater:
            return c == '=' ? State::OperatorDone : State::Stuck;
        case State::Less:
            if (c == '<')   return State::LessLess;
            return c == '=' ? State::OperatorDone : State::Stuck;
        case State::Greater:
            if (c == '>') return State::GreaterGreater;
            return c == '=' ? State::OperatorDone : State::Stuck;
        case State::Amp:
            return (c == '&' || c == '=') ? State::OperatorDone : State::Stuck;
        case State::Pipe:
            return (c == '|' || c == '=') ? State::OperatorDone : State::Stuck;

        // final states with no outgoing arrows:
        // BlockCommentEnd, CharEnd, StringEnd, OperatorDone, Separator, Stuck;

        default:
            return State::Stuck;
    }
}

Token Lexer::getToken() {
    // loop to skip whitespace and comments;
    // every other case ends with a return
    while(true) {
        // nothing left in file
        if(pos_ >= src_.size()) {
            return Token{TokenType::EndOfFile, -1, line_, column_};
        }

        // run the automaton from pos_ until it gets stuck
        State state = State::Start;
        std::size_t i = pos_;
        State lastFinal = State::Stuck;
        std::size_t lastFinalEnd = pos_;

        while (i < src_.size()) {
            State n = next(state, src_[i]);
            if (n == State::Stuck) {
                break;
            }
            state = n;
            ++i;
            if (isFinal(state)) {
                lastFinal = state;
                lastFinalEnd = i;
            }
        }

        // errors:
        // - stuck inside a comment: error right away, no backtracking
        //   (otherwise "/* ..." would come out as the operator "/")
        // - never passed through a final state: nothing to go back to
        bool inComment = state == State::BlockComment || state == State::BlockCommentStar;
        if (inComment || lastFinal == State::Stuck) {
            return Token{errorOf(state), static_cast<int>(pos_), line_, column_};
        }

        // backtracking: the token is the text up to the LAST final state;
        // whatever was read after it stays in src_ and is read again next time
        std::string lexeme = src_.substr(pos_, lastFinalEnd - pos_);
        int line = line_;
        int column = column_;
        advanceTo(lastFinalEnd);

        if (isSkipped(lastFinal)) {
            continue;           // whitespace / comment: no token, go again
        }

        // identifier or keyword? look it up in the keyword table
        if (lastFinal == State::Identifier) {
            int k = keywords_.find(lexeme);
            if (k != -1) {
                return Token{TokenType::Keyword, k, line, column};
            }
        }

        // every other token: its value is its index in the string table
        return Token{typeOf(lastFinal), strings_.add(lexeme), line, column};
    }
}