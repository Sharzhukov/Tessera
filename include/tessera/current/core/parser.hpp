//  parser.hpp (Tessera)
//  Tessera — Math expression parser, evaluator and visualizer.
//
//  Copyright (C) 2026 Alexander Sharzhukov
//
//  This program is free software: you can redistribute it and/or modify
//  it under the terms of the GNU General Public License as published by
//  the Free Software Foundation, either version 3 of the License, or
//  (at your option) any later version.
//
//  This program is distributed in the hope that it will be useful,
//  but WITHOUT ANY WARRANTY; without even the implied warranty of
//  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
//  GNU General Public License for more details.
//
//  You should have received a copy of the GNU General Public License
//  along with this program.  If not, see <https://www.gnu.org/licenses/>.

#pragma once
#include <cctype>
#include <cstddef>
#include <string>
#include <string_view>
#include <utility>
#include <algorithm>
#include <tessera/current/core/lexer.hpp>
#include <tessera/current/core/context.hpp>

class Parser {
public:
    Parser() { m_userDataLine.clear(); }
    void f_inputUserDataLine(std::string& userDataLine) {
        m_userDataLine = userDataLine;
    }

    std::pair<std::string, bool> f_checkLine(std::string& checkUserLine) {
        f_clearSpace(m_userDataLine);
        if (f_checkForPunct(checkUserLine)) { return {"Puncts for line", true}; }
        if (f_checkForMath(checkUserLine)) { return {"Double math symbol", true}; }

        return {"None", false};
    }


    std::string& f_getUserDataLine() { return m_userDataLine; }


private:
    std::string m_userDataLine;

    bool f_isMath(const char ch) {
        std::string mathСhars = "+-*/=%^<>()[]{}!";
        return mathСhars.find_first_of(ch) != std::string::npos;
    }

    bool f_checkForMath(const std::string& lineForSearch) {
        std::string mathСhars = "+-*/=%^<>()[]{}!";
        size_t tmp_currentChars = 0;
        size_t tmp_nextChars = 0;

        for (int i = 0; i < lineForSearch.size(); ++i) {
            tmp_currentChars = lineForSearch.find_first_of(mathСhars, i);
            if ((tmp_currentChars + 1) == lineForSearch.size()) { break; }
            tmp_nextChars = lineForSearch.find_first_of(mathСhars, (tmp_currentChars + 1));
            if ((tmp_currentChars + 1) == tmp_nextChars) {
                return true;
            }
        }

        return false;
    }

    bool f_checkForPunct(const std::string& lineForSearch) {
        std::string tmp_punctSearch = "\"#$&';?@\\_`|~";
        return (lineForSearch.find_first_of(tmp_punctSearch) == std::string::npos) ? (false) : (true);
    }

    void f_clearSpace(std::string& lineForClear) {
        std::erase(lineForClear, ' ');
    }
};
