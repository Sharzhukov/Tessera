//  AtomData.hpp (Tessera)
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

#include <cstddef>
#include <string>

namespace tessera::common {
    enum class TokenKind {
        Invalid,     // Нераспознанный фрагмент ввода.
        Number,      // Числовой литерал, например 42 или 2.5.
        Identifier,  // Имя переменной, функции или константы, например x, sin или pi.
        Plus,        // Знак + для сложения или унарного плюса.
        Minus,       // Знак - для вычитания или унарного минуса.
        Star,        // Знак * для умножения.
        Slash,       // Знак / для деления.
        Caret,       // Знак ^ для возведения в степень.
        LeftParen,   // Открывающая круглая скобка (.
        RightParen,  // Закрывающая круглая скобка ).
        Comma,       // Запятая между аргументами функции.
        End,         // Служебный токен конца ввода.
    };

    struct Token {
        TokenKind m_tokenKind = TokenKind::Invalid;
        std::string m_tokenData;
        int m_tokenPosition = 0;
    };
}
