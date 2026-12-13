//  app/tui/main.cpp (Tessera)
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

#include <iostream>
#include <string>
#include <string_view>

#include <ftxui/component/component.hpp>
#include <ftxui/component/component_options.hpp>
#include <ftxui/component/event.hpp>
#include <ftxui/component/screen_interactive.hpp>
#include <ftxui/dom/elements.hpp>

int main(int argc, char** argv) {
    if (argc == 2 && std::string_view(argv[1]) == "--help") {
        std::cout << "Tessera TUI\nEnter: submit expression. Esc: quit.\n";
        return 0;
    }

    auto screen = ftxui::ScreenInteractive::TerminalOutput();
    std::string expression;
    std::string status = "Type an expression to get started.";

    auto options = ftxui::InputOption::Default();
    options.multiline = false;
    options.on_enter = [&] {
        if (expression.empty()) {
            status = "Enter an expression first.";
            return;
        }

        // The new evaluator will be called here when its API is ready.
        status = "Expression received. The evaluator is not connected yet.";
    };

    auto input = ftxui::Input(&expression, "e.g. 2 + 2 * 3", options);
    auto view = ftxui::Renderer(input, [&] {
        using namespace ftxui;
        return vbox({
            text("Tessera") | bold,
            separator(),
            hbox({text("Expression: "), input->Render() | flex}),
            paragraph(status),
            separator(),
            text("Enter: submit   Esc: quit") | dim,
        }) | border;
    });

    screen.Loop(ftxui::CatchEvent(view, [&](ftxui::Event event) {
        if (event != ftxui::Event::Escape) {
            return false;
        }
        screen.ExitLoopClosure()();
        return true;
    }));
}
