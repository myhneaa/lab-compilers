#include <exception>
#include <fstream>
#include <iomanip>
#include <iostream>

#include "lexer.h"

int main(int argc, char* argv[]) {
    // argv[0] is the program itself, argv[1] is the source, argv[2] the output
    if(argc !=3) {
        std::cerr << "usage: " << argv[0] << " <source_file> <output_file> \n";
        return 1;
    }
    
    try {
        Lexer lexer(argv[1]);           // throws if the file cannot be opened

        std::ofstream out(argv[2]);
        if (!out) {
            std::cerr << "cannot create " << argv[2] << '\n';
            return 1;
        }

        while(true) {
            Token t = lexer.getToken();

            if (t.type == TokenType::EndOfFile) {
                break;
            }

            if (isError(t.type)) {
                out << "lexical error: " << tokenTypeName(t.type)
                    << " at line " << t.line << ", column " << t.column
                    << " (position " << t.value << " in the file)\n";
                break;                  // the analysis stops at the first error
            }

            // one token per line: "type - value", the type padded to 16 characters
            out << std::left << std::setw(16) << tokenTypeName(t.type)
                << "- " << lexer.textOf(t) << '\n';
        }
    } catch (const std::exception& e) {
        std::cerr << "error: " << e.what() << '\n';
        return 1;
    }

    return 0;
}