//
// Created by caden on 5/7/2026.
//

#include "SyntaxAnalyzer.h"

class CriticalError : std::exception {
private: std::string message;
public:
    CriticalError(const std::string& message) : message(message){}
    virtual const char* what() const noexcept {
        return message.c_str();
    }
};
bool SyntaxAnalyzer::rollTok(const std::string &str) {
    if (tlItr == tlVec.end() || tlItr->first != str) {
        return false;
    }
    ++tlItr;
    return true;
}
bool SyntaxAnalyzer::critTok(const std::string &str) {
    if (tlItr == tlVec.end() || tlItr->first != str) {
        throw new CriticalError("Critical error: Expected \""+str +"\"" + ", Got " + "\"" + tlItr->first + "\"");
    }
    ++tlItr;
    return true;
}

SyntaxAnalyzer::SyntaxAnalyzer(std::ifstream &source) {
    std::string line;
    while (std::getline(source, ))
}
