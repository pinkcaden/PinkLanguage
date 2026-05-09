//
// Created by caden on 5/7/2026.
//

#ifndef BESTLANGUAGEEVER_SYNTAXANALYZER_H
#define BESTLANGUAGEEVER_SYNTAXANALYZER_H
#include <istream>
#include <ostream>
#include <vector>
#include <string>
#include <map>

class SyntaxAnalyzer {

public:
    SyntaxAnalyzer(std::ifstream& source);
    bool process(std::ofstream& symbols);
private:
    std::vector<std::pair<std::string, std::string>> tlVec;
    std::vector<std::pair<std::string, std::string>>::iterator tlItr;
    std::map<std::string, std::string>;
    bool rollTok(const std::string &str);
    bool critTok(const std::string &str);
};


#endif //BESTLANGUAGEEVER_SYNTAXANALYZER_H