//  token.cpp (Tessera)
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

#include <tessera/legacy/core/token.hpp>

namespace tessera::legacy {
    namespace core {
        token::token() : m_memoryAtomList{} {}
        token::~token() {}

        void token::SetAtomList(const std::vector<Atom>& atomList) {
            m_memoryAtomList = atomList;
        }

        std::vector<Atom> token::GetAtomList() const {
            return m_memoryAtomList;
        }

        void token::PrintMathToken() {
            for (size_t i = 0; i < m_memoryAtomList.size(); i++) {
                std::cout << "atom " << m_memoryAtomList[i].GetAtomPosition() << ": " << m_memoryAtomList[i].GetAtomValue() << std::endl;
            }
        }
    }
}
