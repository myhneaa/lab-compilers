#pragma once

#include <map>
#include <ostream>
#include <string>
#include <vector>

// a symbol of the grammar ("E", "E'", "+", "a"...)
// nonterminals are the symbols that appear on the left of some rule;
// every other symbol is a terminal
using Symbol = std::string;

// the right-hand side of one production, e.g. E + T -> {"E", "+", "T"}
using Body = std::vector<Symbol>;

// G = (VN, VT, S, P)
struct Grammar {
    std::vector<Symbol> nonterminals;
    std::map<Symbol, std::vector<Body>> rules;

    bool isNonterminal(const Symbol& s) const;
};

// reads grammar from a file, one nonterminal per line:
// E -> E + T | a
// symbols are separated by spaces. Empty lines and lines starting with # are ignored
// throws std::runtime_error with a message if file is invalid.
Grammar readGrammar(const std::string& path);

// checks preconditions of the algorithm: no lambda productions (written &) and no renamings (A -> B)
// throws std::runtime_error if one is found
void checkPreconditions(const Grammar& g);

// writes the grammar in the same format as readGrammar reads
void printGrammar(std::ostream& out, const Grammar& g);