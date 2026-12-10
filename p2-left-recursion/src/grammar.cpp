#include "grammar.h"

#include <fstream>
#include <sstream>
#include <stdexcept>

bool Grammar::isNonterminal(const Symbol& s) const {
    return rules.count(s) > 0;
}

Grammar readGrammar(const std::string& path) {
    std::ifstream in(path);
    if (!in) {
        throw std::runtime_error("cannot open " + path);
    }

    Grammar g;
    std::string line;
    int lineNo = 0;

    while (std::getline(in, line)) {
        ++lineNo;
        const std::string where = "line " + std::to_string(lineNo) + ": ";

        // split the line into words separated by spaces
        std::istringstream words(line);
        std::vector<std::string> w;
        std::string word;
        while (words >> word) {
            w.push_back(word);
        }

        if (w.empty() || w[0][0] == '#') {
            continue;                               // empty line or commenet
        }

        if(w.size() < 3 || w[1] != "->") {
            throw std::runtime_error(where + "expected A -> ...");
        }

        const Symbol& left = w[0];
        if(g.isNonterminal(left)) {
            throw std::runtime_error(where + left + " already has a line");
        }
        g.nonterminals.push_back(left);
        std::vector<Body>& bodies = g.rules[left];  // creates and empty list

        // the words after "->" are bodies separated by "|"
        Body body;
        for (std::size_t i = 2; i <= w.size(); ++i) {
            if (i == w.size() || w[i] == "|") {     // a body ends here
                if(body.empty()) {
                    throw std::runtime_error(where + "empty alternative");
                }
                bodies.push_back(body);
                body.clear();
            } else {
                body.push_back(w[i]);
            }
        }
    }

    if (g.nonterminals.empty()) {
        throw std::runtime_error("the grammar has no rules");
    }
    return g;
}

void checkPreconditions(const Grammar& g) {
    for (const Symbol& a : g.nonterminals) {
        for (const Body& body : g.rules.at(a)) {
            for (const Symbol& s : body) {
                if (s == "&") {
                    throw std::runtime_error("lambda production for " + a);
                }
            }
            if (body.size() == 1 && g.isNonterminal(body[0])) {
                throw std::runtime_error("renaming " + a + " -> " + body[0]);
            }
        }
    }
}

void printGrammar(std::ostream& out, const Grammar& g) {
    for (const Symbol& a : g.nonterminals) {
        out << a << " ->";
        const std::vector<Body>& bodies = g.rules.at(a);
        for (std::size_t i = 0; i < bodies.size(); ++i) {
            if (i > 0) {
                out << " |";
            }
            for (const Symbol& s : bodies[i]) {
                out << ' ' << s;
            }
        }
        out << '\n';
    }
}
