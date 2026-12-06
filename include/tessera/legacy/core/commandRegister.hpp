//  commandRegister.hpp (Tessera)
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
#include <tessera/legacy/common/common.hpp>
#include <tessera/legacy/core/command.hpp>

namespace tessera::legacy {
    namespace core {
        class commandRegister
        {
        private:
            std::vector<command> m_commandList;
        public:
            commandRegister();
            ~commandRegister();

            void RegisterCommand(const command& cmd);
            void PrintCommandList();
        };
    }
}
