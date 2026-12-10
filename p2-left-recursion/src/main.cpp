#include <exception>
#include <fstream>
#include <iostream>

#include "grammar.h"
#include "left_recursion.h"

int main(int argc, char* argv[]) {
    if (argc != 3) {
        std::cerr << "usage: " << argv[0] << " <grammar_file> <output_file>\n";
        return 1;
    }

    std::ofstream out(argv[2]);
    if (!out) {
        std::cerr << "cannot create " << argv[2] << '\n';
        return 1;
    }

    try {
        Grammar g = readGrammar(argv[1]);
        checkPreconditions(g);

        out << "Initial grammar:\n";
        printGrammar(out, g);

        eliminateLeftRecursion(g);

        out << "\nWithout left recursion:\n";
        printGrammar(out, g);
    } catch (const std::exception& e) {
        out << "error: " << e.what() << '\n';
        return 1;
    }
    return 0;
}