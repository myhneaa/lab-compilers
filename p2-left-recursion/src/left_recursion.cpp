#include "left_recursion.h"

#include <algorithm>

// a name that is not used yet: A', or A'' if A' exists
static Symbol freshName (const Grammar& g, const Symbol& a) {
    Symbol name = a + "'";
    while (g.isNonterminal(name)) {
        name += "'";
    }
    return name;
}

// removes repeated bodies, keeping the first occurence of each
static void removeDuplicates(std::vector<Body>& bodies) {
    std::vector<Body> unique;
    for (const Body& b : bodies) {
        if (std::find(unique.begin(), unique.end(), b) == unique.end()) {
            unique.push_back(b);
        }
    }
    bodies = unique;
}

// algorithm 18 =====================================================

void eliminateImmediate(Grammar& g, const Symbol& a) {
    std::vector<Body> alphas;   // A -> A alpha: we keep only alpha
    std::vector<Body> betas;    // A -> beta: does not start with A

    for (const Body& body : g.rules[a]) {
        if(body[0] == a) {
            alphas.push_back(Body(body.begin() + 1, body.end()));
        } else {
            betas.push_back(body);
        }
    }

    if (alphas.empty()) {
        return;                 // no immediate left recursion for A
    }

    const Symbol a2 = freshName(g, a);

    // A -> b1 | ... | bn | b1 A' | ... | bn A'
    std::vector<Body> newA = betas;
    for (Body b : betas) {
        b.push_back(a2);
        newA.push_back(b);
    }

    // A' -> a1 | ... | am | a1 A' | ... | am A'
    std::vector<Body>newA2 = alphas;
    for (Body al : alphas) {
        al.push_back(a2);
        newA2.push_back(al);
    }

    g.rules[a] = newA;
    g.rules[a2] = newA2;

    // put A' right after A, so the grammar is printed in a readable order
    auto pos = std::find(g.nonterminals.begin(), g.nonterminals.end(), a);
    g.nonterminals.insert(pos + 1, a2);
}

// algorithm 19 =====================================================

void eliminateLeftRecursion(Grammar& g) {
    // (0) A1, ..., An: the nonterminals of the ORIGINAL grammar
    const std::vector<Symbol> order = g.nonterminals;

    for (std::size_t i = 0; i < order.size(); ++i) {
        const Symbol& ai = order[i];

        // (2.1) replace every Ai -> Aj u (j - i) with Ai -> v u
        // for every rule Aj -> v
        for (std::size_t j = 0; j < i; ++j) {
            const Symbol& aj = order[j];
            std::vector<Body> result;

            for (const Body& body : g.rules[ai]) {
                if (body[0] == aj) {
                    for (const Body& v : g.rules[aj]) {
                        Body nb = v;                                        // v
                        nb.insert(nb.end(), body.begin() + 1, body.end());  // v u
                        result.push_back(nb);
                    }
                } else {
                    result.push_back(body);
                }
            }
            removeDuplicates(result);
            g.rules[ai] = result;
        }
        // (2.2) now Ai can only be immediately left recursive
        eliminateImmediate(g, ai);
    }
} 