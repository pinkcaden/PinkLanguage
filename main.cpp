// Caden Pink

#include <fstream>
#include <ostream>
#include <iostream>
#include "LexAnalyzer.h"
#include "SyntaxAnalyzer.h"

int main() {
    std::ifstream lexeme_tokens("lexemetokens.txt");
    std::ifstream source("source.txt");
    std::ofstream out("sourcepairs.txt");
    LexAnalyzer lexAnalyzer = LexAnalyzer(lexeme_tokens);
    if (lexAnalyzer.process(source, out)) {
        std::cout << "compiled successfully";
    } else {
        std::cout << "failed to compile\n";
    }
    std::ifstream sourcePairs("sourcepairs.txt");
    std::ofstream symbols("sourcesymbols.txt");
    SyntaxAnalyzer synAnalyzer = SyntaxAnalyzer(sourcePairs);

    return 0;
}