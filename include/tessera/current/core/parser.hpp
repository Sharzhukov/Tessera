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
#include <tessera/current/core/lexer.hpp>
#include <tessera/current/core/context.hpp>
#include <utility>

class Parser {
private:
    std::string m_userDataInput;

    size_t isPunct(char ch) {
        std::string punctChars = "\"#$&';?@\\_`|~";
        return (punctChars.find(ch) != std::string::npos);
    }
    size_t isPunct(std::string str) {
        std::string punctChars = "\"#$&';?@\\_`|~";
        return ((punctChars.find(str) != std::string::npos)) ? (true) : (false);
    }
    size_t isMath(char ch) {
        std::string mathСhars = "+-*/=%^<>()[]{}!";
        return (mathСhars.find(ch) != std::string::npos);
    }



    bool searchDouble() {
        // TODO: inspect the expression for numeric tokens after lexing.
        return isPunct(m_userDataInput);
    }

public:
    bool userDataInput(std::string userData) {
        // TODO: validate and parse this input.
        (void)userData;
        return true;
    }
};
