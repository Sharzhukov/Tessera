# Tessera — Technical Specification v0.1

This is the **target behavior** for v0.1, not a list of working features.
Today `tessera` reads a line and prints a placeholder; `tessera_tui` accepts
input in an interactive terminal and acknowledges it. Neither computes the
result. The current lexer and parser are being rebuilt.

Start with the [build guide](CMake-Short%20Build.md) to run either interface,
or use the [code specification](Code-Spec-v0.1.md) to work on the engine.

## 1. Project goal

Build a program that:

- accepts a mathematical expression as text,
- reads it, computes the result,
- reports syntax and semantic errors in a clear way.

The first version targets a line-based **console REPL**. FTXUI is an optional
second front end in the terminal, not a desktop window. Both should eventually
use the same engine. A desktop GUI, plotting, matrices, and physics are outside
this scope.

**Name:** Tessera.
**Style:** C++17, cross-platform (macOS / Linux / Windows).

---

## 2. What the user sees

The program starts, prints a `> ` prompt, reads a line, prints the result or an error, and shows the prompt again. The loop continues until the user exits.

**Target session (not the current output):**

```
Tessera v0.1.0
Type 'exit' or press Ctrl+D to quit.

> 2 + 2 * 3
= 8

> (2 + 2) * 3
= 12

> sqrt(16)
= 4

> sin(pi / 2)
= 1

> 2 ^ 3 ^ 2
= 512

> 1 / 0
Error: Division by zero

> 2 +
Error: Unexpected end of input at position 3

> exit
Bye.
```

**Interface requirements:**

- Prompt `> ` before every line.
- Result printed as `= <number>`.
- Error printed as `Error: <message>`.
- An error does **not** terminate the program — the loop continues.
- Empty line — ignored.
- `exit` or EOF — terminates the program.

---

## 3. Three conceptual layers

The program **must** be split into three independent layers.

### Layer 1 — Reading the text

Takes a **string**. Returns a **list of atomic units** (called *tokens* in compiler terminology). This layer does not know about the structure of the expression and does not compute anything.

### Layer 2 — Building the structure

Takes a **list of atomic units**. Returns a **tree** that describes the structure of the expression. This layer does not compute anything, but knows about operator precedence and syntax.

### Layer 3 — Computing the result

Takes a **tree** and **variable values**. Returns a **number**. This layer does not know about the text.

**Rule:** each layer must not reach into the internals of its neighbors. Only through a public interface.

---

## 4. Layer 1 — reading the text

### 4.1. What is an atomic unit

An atomic unit is the smallest meaningful piece of input. For example, `2 + sin(x)` produces:

- "number 2"
- "plus"
- "identifier `sin`"
- "opening parenthesis"
- "identifier `x`"
- "closing parenthesis"
- "end of input"

### 4.2. Categories

The minimum set to recognize:

| Category | Example input |
|---|---|
| Number | `42`, `3.14`, `0.5` |
| Identifier | `x`, `sin`, `pi`, `my_var` |
| Operator `+` | `+` |
| Operator `-` | `-` |
| Operator `*` | `*` |
| Operator `/` | `/` |
| Operator `^` | `^` |
| Opening parenthesis | `(` |
| Closing parenthesis | `)` |
| Comma | `,` |
| End of input | (service) |
| Unrecognized | `@`, `#`, `$`, ... |

**Every atomic unit** carries:

- its category,
- the original text,
- its zero-based position in the original input, for error messages.

The current `Token` stores the literal text, not a separate numeric value.
Convert the text when creating a numeric AST node unless the token
representation is deliberately extended later.

### 4.3. Behavior requirements

1. **Spaces, tabs, line breaks** between units are ignored.
2. **A number** starts with a digit. It may contain one dot and digits after it. Examples: `42`, `3.14`. **Not supported** in v0.1: `1e5`, `0x1F`, `.5`, `1.`.
3. **An identifier** starts with a letter or underscore and continues with letters, digits, or underscores.
4. **Operators and parentheses** are single characters. Not supported in v0.1: `**`, `//`, `==`, `<=`, `>=`.
5. **Unrecognized characters** become units of the "unrecognized" category with the character itself in the text field. **No exception is thrown** — the next layer decides what to do.
6. **At the end of the list**, a service unit of category "end of input" is always added. This simplifies the next layer.

---

## 5. Layer 2 — building the tree

### 5.1. What is an expression tree

The tree describes the **structure** of the expression, taking precedence into account. Example: `2 + 3 * 4` is parsed so that `3 * 4` is the **right subtree** of `+`, because multiplication binds tighter.

Graphically:

```
       (+)
      /   \
     2    (*)
         /   \
        3     4
```

### 5.2. Operator precedence (from lowest to highest)

1. Addition `+`, subtraction `-`
2. Multiplication `*`, division `/`
3. Unary minus `-`, unary plus `+`
4. Power `^` — **right-associative**
5. Function call, parentheses, numbers, variables

### 5.3. Associativity

- `+`, `-`, `*`, `/` are **left-associative**: `2 - 3 - 4` parses as `(2 - 3) - 4`.
- `^` is **right-associative**: `2 ^ 3 ^ 2` parses as `2 ^ (3 ^ 2) = 512`.

### 5.4. Grammar (formal description)

```
expression  →  term (("+" | "-") term)*
term        →  unary (("*" | "/") unary)*
unary       →  ("-" | "+") unary | power
power       →  primary ("^" unary)?
primary     →  NUMBER
            |  IDENTIFIER "(" args? ")"
            |  IDENTIFIER
            |  "(" expression ")"
args        →  expression ("," expression)*
```

**Read it like this:**

- `expression` — a `term`, followed by zero or more pairs of `(+ or -) term`.
- `term` — a `unary`, followed by zero or more pairs of `(* or /) unary`.
- `unary` — a sign followed by another `unary`, or a `power`.
- `power` — either a `primary`, or `primary ^ unary` (note: the **right side** is `unary`, not `power`).
- `primary` — a number, an identifier with optional parentheses (function call), an identifier, or `( expression )`.

### 5.5. Recommended implementation

**Recursive descent:** one function per precedence level. Each function calls the next one in the chain. `primary` is the "leaf" — that is where recursion ends.

### 5.6. Error handling

Report syntax errors with a **zero-based position** in the original input.
For unexpected EOF, use the input length:

- `Unexpected token at position N: '<lexeme>'`
- `Expected ')' at position N`
- `Unexpected end of input at position N`

**Situations that must be errors:**

- `2 +` — no right operand
- `(2 + 2` — missing closing parenthesis
- `2 2` — two numbers in a row without an operator
- `2 @ 2` — unrecognized character
- (empty string) — no expression
- `sin(` — no argument and no closing parenthesis
The parser checks call syntax. The evaluator checks the function name and
argument count, so `sin(1, 2, 3)` can parse as a call and then fail evaluation.

---

## 6. Layer 3 — computing the result

### 6.1. Purpose

Walks the tree, returns a number. Keeps a map of variables.

### 6.2. Behavior

- **Number** — returned as is.
- **Variable** — looked up in the map. Found → its value. Not found → exception `Unknown variable: <name>`.
- **Unary minus** — negation.
- **Unary plus** — value unchanged.
- **`+`, `-`, `*`** — arithmetic.
- **`/`** — if the right operand is zero → exception `Division by zero`.
- **`^`** — power (can use `std::pow`).

### 6.3. Built-in functions

Minimum set for v0.1:

| Name | Arguments | Purpose |
|---|---|---|
| `sin` | 1 | sine |
| `cos` | 1 | cosine |
| `tan` | 1 | tangent |
| `sqrt` | 1 | square root |
| `abs` | 1 | absolute value |
| `log` | 1 | natural logarithm |
| `exp` | 1 | exponential |
| `pow` | 2 | power |

**Requirements:**

- Trigonometric functions take angles in radians.
- Unknown function → exception `Unknown function: <name>`.
- Wrong number of arguments → exception `<name> expects N argument(s)`.

### 6.4. Variables

- Stored in a map `name → value`.
- Added **from outside** (through a public method). The parser **does not create** variables.
- When the REPL starts, two constants are set: `pi` and `e`.

---

## 7. Testing requirements

**Tests are part of the specification.** Code is not considered done without them.

### 7.1. Coverage for Layer 1

- an integer number, a number with a dot;
- each operator separately;
- parentheses and comma;
- an identifier;
- a full expression (several unit categories);
- spaces, tabs and line breaks between tokens are ignored;
- an unrecognized character → a unit of category "unrecognized";
- "end of input" is appended at the end;
- the position of a unit in the source string is correct.

### 7.2. Coverage for Layers 2 + 3

- simple addition;
- precedence of `*` over `+`;
- parentheses change the order;
- unary minus;
- **right-associativity of `^`** (`2^3^2 = 512`);
- precedence of `^` over unary minus (`-2^2 = -4`, not `4`);
- function calls: 1 argument, 2 arguments;
- nested calls (`sqrt(sqrt(16)) = 2`);
- unknown function → error;
- unknown variable → error;
- division by zero → error;
- syntax errors: `2 +`, `(2 + 2`, `2 2`, `2 @ 2`, empty string, `sin(`.

### 7.3. Tools

- The existing **Catch2 v3** tests cover the legacy context. They run only
  with legacy and the core library enabled.
- CTest also checks CLI startup and exit, and TUI `--help`. These smoke tests
  do not cover calculation. The scenarios above are still to be implemented
  for the current engine.
- Tests are run through `ctest`.
- Recommended: write tests **as you go** — first failing, then green (**TDD**).

### 7.4. Coverage targets

Goals for the new engine: **80%** for the lexer/parser and **90%** for the evaluator. CI does not currently enforce coverage.

---

## 8. What is NOT in v0.1

Out of scope for the v0.1 engine:

- a desktop GUI, function plotting and other visualizations (FTXUI is terminal-only);
- matrices, vectors, complex numbers;
- physics formulas;
- scientific notation `1e5`;
- hex `0x1F`;
- factorial `!`, modulo `%`, bitwise operators;
- comparison operators `<`, `>`, `==`, `!=`;
- assignments inside expressions; variable values come from the evaluator's context;
- command history;
- multi-line input;
- user-defined functions;
- derivatives, integrals, limits.

All of that — **separate versions** (v0.2, v0.3, ...).

---

## 9. Naming (non-binding recommendations)

You are free to choose your own names. For reference, common terms in the C++ community:

| Concept | Common term |
|---|---|
| Layer 1 | Lexer, Tokenizer |
| Layer 2 | Parser |
| Layer 3 | Evaluator, Interpreter |
| Atomic unit | Token |
| Tree | AST, Expression tree |
| Unit category | TokenType, TokenKind |
| Tree node | Expr, AstNode |

**Code style:** PascalCase for types, snake_case or camelCase for methods — choose **one** and stick with it.

---

## 10. Definition of Done for v0.1

A version is considered done when:

- [ ] All mandatory tests are green (`ctest --preset macos-debug`).
- [ ] Coverage measured and compared with the §7.4 goals.
- [ ] The REPL handles `2+2*3`, `sqrt(16)`, `sin(pi/2)`, `2^3^2`.
- [ ] The REPL does not crash on bad input.
- [ ] Build is clean on `linux-debug-strict` (no warnings).
- [ ] Build is clean under ASan (`macos-debug-asan` or `linux-debug-asan`).
- [ ] README updated: what it does, how to build, how to run, example.
- [ ] CI (GitHub Actions) is green.
- [ ] Tag `v0.1.0` created, GitHub Release published.

---

## 11. Implementation order

1. Lex one token category at a time and test its text and source position.
2. Build the parser from a single number up to operators, parentheses and calls.
3. Evaluate the tree and test variables, functions and failures independently.
4. Connect the engine to the CLI, then reuse it in the FTXUI front end.

See [CI and releases](CI-CD.md) before tagging a stable version. A development
prerelease can exist before these goals are finished.
