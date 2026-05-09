//
// Created by caden on 5/7/2026.
//

#include "LexAnalyzer.h"

void LexAnalyzer::dump() {
    std::cout << "\n    LEX ANALYZER CONTENTS:\n";
    std::cout << "===================================\n";
    std::cout << "LEXEME TOKEN PAIRS: \n";
    std::map<std::string, std::string>::iterator it = lexTokIn.begin();
    while (it != lexTokIn.end()) {
        std::cout << it->first << " : " << it->second << std::endl;
        ++it;
    }
    std::cout << "DELIM PAIRS: \n";
    it = delim.begin();
    while (it != delim.end()) {
        std::cout << it->first << " : " << it->second << std::endl;
        ++it;
    }
    std::cout << "DOUBLE DELIM PAIRS: \n";
    it = delim2.begin();
    while (it != delim2.end()) {
        std::cout << it->first << " : " << it->second << std::endl;
        ++it;
    }
}


LexAnalyzer::LexAnalyzer(std::ifstream &lexTok) {
    std::string lex, tok;
    while (lexTok >> lex >> tok) {
        if (tok[0] == 's') {
            if (lex.length() == 2) {
                delim2[lex] = tok;
            } else if (lex.length() == 1) {
                delim[lex] = tok;
            }
        } else {
            lexTokIn[lex] = tok;
        }
    }
}

bool LexAnalyzer::flushBuffer(std::string &buff, std::ofstream &out) {
    int i = 1;
    bool wasDot = buff[0] == '.';
    if (!buff.empty()) {
        if (lexTokIn.contains(buff)) {
            out << lexTokIn[buff] << " " << buff << "\n";
        } else if (isdigit(buff[0]) || wasDot){
            while (++i < buff.length()) {
                if (buff[i] == '.') {
                    if (wasDot) {
                        return false;
                    }
                    wasDot = true;
                } else if (!isdigit(buff[i])) {
                    return false;
                }
            }
            if (wasDot) {
                out << "u_fl " << buff << "\n";
            } else {
                out << "u_in " << buff << "\n";
            }

        } else if (buff[0] == '_' || isalpha(buff[0])) {
            while (++i < buff.length()) {
                if (!isalnum(buff[i])) {
                    return false;
                }
            }
            out << "u_id " << buff << "\n";
        }

        buff = "";
    }
    return true;
}

bool LexAnalyzer::process(std::ifstream &source, std::ofstream &out) {
    std::string line;
    bool inStr = false;
    std::string strChar;
    std::string thisStr;
    std::string thisWord;
    std::string cur;
    std::string cur2;

    while (std::getline(source, line)) {
        int i = 0;
        while (i < line.length()) {
            cur = line[i];
            cur2 = line.substr(i, 2);
            if (cur == "\"") {
                if (inStr) {
                    if (!isEscaped(line, i)) {
                        inStr = false;
                        out << "u_tx" << " " << thisStr << "\n";
                        thisStr = "";
                    } else {
                        thisStr += cur;
                    }
                } else {
                    inStr = true;
                }
            } else {
                if (inStr) {
                    thisStr += cur;
                } else if (cur == " ") {
                    if (!flushBuffer(thisWord, out)) {
                        return false;
                    }
                } else if (matchDelim(cur)) {
                    if (!flushBuffer(thisWord, out)) {
                        return false;
                    }
                    out << delim[cur] << " " << cur << "\n";
                } else if (matchDelim(cur2)) {
                    if (!flushBuffer(thisWord, out)) {
                        return false;
                    }
                    out << delim2[cur2] << " " << cur2 << "\n";
                    i++;
                } else {
                    thisWord += cur;
                }
            }
            i++;
        }
        if (inStr) {
            thisStr += "\\n";
        } else {
        }
    }
    return true;
}
bool LexAnalyzer::matchDelim(const std::string &str) {
    switch (str.length()) {
        case 1:
            return delim.contains(str);
        case 2:
            return delim2.contains(str);
    }
    return false;
};


bool LexAnalyzer::isEscaped(const std::string &source, int index) {
    int count = 0;
    while (source[--index] == '\\') {
        count++;
    }
    return count % 2 == 1;
}
