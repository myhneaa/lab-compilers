#pragma once

#include "grammar.h"

// algorithm 18: removes the immediate left recursion of nonterminal a
//  A -> A a1 | ... | A am | b1 | ... | bn
// becomes
//  A -> b1 | ... | bn | b1 A' | ... | bn A'
//  A' -> a1 | ... | am | a1 A' | ... | am A'
// does nothing if A has no rule that starts with A
void eliminateImmediate(Grammar& g, const Symbol& a);

// algorithm 19: removes all left recursions (immediate and indirect)
void eliminateLeftRecursion(Grammar& g);