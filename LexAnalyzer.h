//
// Created by caden on 5/7/2026.
//

#ifndef BESTLANGUAGEEVER_LEXANALYZER_H
#define BESTLANGUAGEEVER_LEXANALYZER_H

#include <map>
#include <string>
#include<fstream>
#include <iostream>

class LexAnalyzer {
public:
    LexAnalyzer(std::ifstream& lexTok);
    void dump();
    bool process(std::ifstream& source, std::ofstream& out);
    bool isEscaped(const std::string &source, int index);
    bool matchDelim(const std::string& str);
    bool flushBuffer(std::string& buff, std::ofstream& out);

private:
    bool readSource();
    std::map<std::string, std::string> lexTokIn;
    std::map<std::string, std::string> delim;
    std::map<std::string, std::string> delim2;
};


#endif //BESTLANGUAGEEVER_LEXANALYZER_H