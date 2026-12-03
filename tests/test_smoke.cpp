//  tests/main.cpp (Tessera)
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

#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>
#include <tessera/legacy/core/context.hpp>

TEST_CASE("legacy context can read and overwrite variables") {
    tessera::legacy::core::context context;
    REQUIRE(context.GetVariable("missing") == 0.0);
    context.SetVariable("x", 2.5);
    REQUIRE(context.GetVariable("x") == 2.5);
    context.SetVariable("x", -3.0);
    REQUIRE(context.GetVariable("x") == -3.0);
}

TEST_CASE("legacy context starts with mathematical constants") {
    const tessera::legacy::core::context context;
    REQUIRE(context.m_constants.at(tessera::common::AtomConstant::e_pi) == Catch::Approx(3.141592653589793));
    REQUIRE(context.m_constants.at(tessera::common::AtomConstant::e_euler) == Catch::Approx(2.718281828459045));
}
