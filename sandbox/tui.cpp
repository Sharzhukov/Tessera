//  sandbox/main.cpp (Tessera)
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

#include <algorithm>
#include <cctype>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <string_view>
#include <vector>

#include <ftxui/component/component.hpp>
#include <ftxui/component/component_options.hpp>
#include <ftxui/component/event.hpp>
#include <ftxui/component/screen_interactive.hpp>
#include <ftxui/dom/elements.hpp>
#include <tessera/legacy/core/lexer.hpp>
#include <tessera/legacy/core/parser.hpp>

namespace {

struct Evaluation {
    bool ok;
    std::string message;
    std::string tokens;
};

bool is_number(const std::string& token) {
    constexpr std::string_view digits = "0123456789";
    return !token.empty() && digits.find(token.front()) != std::string_view::npos &&
           token.find_first_not_of("0123456789.") == std::string::npos &&
           std::count(token.begin(), token.end(), '.') <= 1;
}

// The legacy parser assumes valid stacks. Reject malformed or unsupported
// token sequences at the sandbox boundary; the current parser is not involved.
bool is_numeric_expression(const std::vector<std::string>& tokens) {
    bool needs_operand = true;
    std::size_t open = 0;
    for (const auto& token : tokens) {
        if (needs_operand && token == "(") {
            ++open;
        } else if (needs_operand && is_number(token)) {
            needs_operand = false;
        } else if (!needs_operand && token == ")" && open > 0) {
            --open;
        } else if (!needs_operand && token.size() == 1 &&
                   std::string_view("+-*/^").find(token.front()) != std::string_view::npos) {
            needs_operand = true;
        } else {
            return false;
        }
    }
    return !needs_operand && open == 0;
}

// Legacy reports evaluation errors to cout. Keep them inside the panel.
class CaptureOutput {
public:
    explicit CaptureOutput(std::ostream& output)
        : original_(std::cout.rdbuf(output.rdbuf())) {}
    ~CaptureOutput() { std::cout.rdbuf(original_); }
    CaptureOutput(const CaptureOutput&) = delete;
    CaptureOutput& operator=(const CaptureOutput&) = delete;

private:
    std::streambuf* original_;
};

Evaluation evaluate(const std::string& expression) {
    if (expression.size() > 256) {
        return {false, "Use at most 256 bytes.", {}};
    }
    if (expression.empty() || !std::all_of(expression.begin(), expression.end(), [](unsigned char ch) {
            return std::isspace(ch) != 0 ||
                   std::string_view("0123456789.+-*/^()").find(static_cast<char>(ch)) !=
                       std::string_view::npos;
        })) {
        return {false, "Enter a numeric expression, e.g. (2 + 3) * 4.", {}};
    }

    std::ostringstream diagnostics;
    CaptureOutput capture(diagnostics);
    tessera::legacy::core::lexer lexer;
    lexer.SetUserDataString(expression);
    if (!lexer.TransformDataToToken()) {
        return {false, diagnostics.str(), {}};
    }

    const auto tokens = lexer.GetTokensUserData();
    std::string token_line;
    for (const auto& token : tokens) {
        if (!token_line.empty()) token_line += "  ";
        token_line += token;
    }
    if (!is_numeric_expression(tokens)) {
        return {false, "Expected numbers and binary operators; check the parentheses.", token_line};
    }

    tessera::legacy::core::parser parser;
    parser.SetTokensData(tokens);
    if (!parser.TransformTokenToResult()) {
        auto error = diagnostics.str();
        if (!error.empty() && error.back() == '\n') error.pop_back();
        return {false, error.empty() ? "Legacy evaluation failed." : error, token_line};
    }

    std::ostringstream answer;
    answer << std::setprecision(12) << parser.GetResultMath();
    return {true, answer.str(), token_line};
}

int run_tui() {
    using namespace ftxui;
    auto screen = ScreenInteractive::TerminalOutput();
    std::string expression;
    Evaluation result{false, "Try 2 + 2 * 3.", {}};
    bool submitted = false;

    auto options = InputOption::Default();
    options.multiline = false;
    options.on_enter = [&] {
        result = evaluate(expression);
        submitted = true;
    };
    auto input = Input(&expression, "(2 + 3) * 4", options);
    auto view = Renderer(input, [&] {
        const auto accent = Color::CyanLight;
        const Color status_color = !submitted ? Color()
            : Color(result.ok ? Color::GreenLight : Color::RedLight);
        return vbox({
            hbox({text(" TESSERA / SANDBOX") | bold | color(accent),
                  filler(), text("LEGACY ") | dim}),
            separator(),
            hbox({text("  > ") | bold | color(accent), input->Render() | flex}),
            separator(),
            hbox({text(result.ok ? "  = " : "  > ") | color(status_color),
                  paragraph(result.message) | color(status_color) | flex}),
            paragraph(result.tokens.empty() ? "  Tokens: -" : "  Tokens: " + result.tokens) | dim,
            separator(),
            text("  Enter: evaluate    Esc: quit") | dim,
        }) | border;
    });
    screen.Loop(CatchEvent(view, [&](Event event) {
        if (event != Event::Escape) return false;
        screen.ExitLoopClosure()();
        return true;
    }));
    return 0;
}

}  // namespace

int main(int argc, char** argv) {
    if (argc == 2 && std::string_view(argv[1]) == "--help") {
        std::cout << "Tessera legacy sandbox TUI\nEnter: evaluate. Esc: quit.\n"
                     "Use --eval \"expression\" for a non-interactive check.\n";
        return 0;
    }
    if (argc == 3 && std::string_view(argv[1]) == "--eval") {
        const auto result = evaluate(argv[2]);
        auto& output = result.ok ? std::cout : std::cerr;
        output << (result.ok ? "Result: " : "Error: ") << result.message << '\n';
        return result.ok ? 0 : 1;
    }
    if (argc != 1) {
        std::cerr << "Usage: tessera_sandbox_tui [--help | --eval EXPRESSION]\n";
        return 2;
    }
    return run_tui();
}
