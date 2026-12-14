# Tessera

![C++17](https://img.shields.io/badge/C%2B%2B-17-blue.svg)
![CMake](https://img.shields.io/badge/CMake-3.25%2B-green.svg)
![Platform](https://img.shields.io/badge/platform-macOS%20%7C%20Linux%20%7C%20Windows-lightgrey.svg)
![License](https://img.shields.io/badge/license-GPL--3.0-yellow.svg)

> **Math expression parser, evaluator and visualizer.**

Tessera is a C++17 project for parsing and evaluating mathematical expressions, with function plotting planned for a later version.

**Status:** early development. The cross-platform CLI starts, accepts input, and exits, but the main executable does not yet evaluate expressions. The legacy sandbox is for experiments, not the public CLI. See the [roadmap](#-roadmap).
---

## ✨ Features

### Working now

- ✅ **CMake build system** — presets for macOS / Linux / Windows
- ✅ **Test infrastructure** — Catch2 + CTest, ready to use
- ✅ **Cross-platform** — one codebase, three operating systems

### In progress (v0.1)

- 🚧 **Read math expressions** — turn text into a structured form
- 🚧 **Compute results** — support for `+ - * / ^`, parentheses, and common functions
- 🚧 **Connect the console to the evaluator** — display a result or error
- 🚧 **Error reporting** — clear messages when something is wrong

### Planned

- **v0.2** — Matrices and vectors
- **v0.3** — Graphical interface (window, menu, input field)
- **v0.4** — Function plotting (`y = f(x)`)
- **v0.5** — Physics module (kinematics, dynamics)
- **v0.6** — Complex numbers
- **v1.0** — Stable public release

---

## 🛠 Requirements

| Tool | Minimum version |
|---|---|
| CMake | 3.25 |
| C++ compiler | C++17: Apple Clang on macOS, GCC on Linux, or MSVC on Windows (Visual Studio 2022 in CI) |
| Ninja | Required by the presets |
| Git | any |

---

## 🚀 Build

Run these commands from the repository root. The first test build downloads Catch2 via Git.

### macOS

```bash
cmake --preset macos-debug
cmake --build --preset macos-debug
ctest --preset macos-debug --no-tests=error
```

### Linux

```bash
cmake --preset linux-debug
cmake --build --preset linux-debug
ctest --preset linux-debug --no-tests=error
```

### Windows

Open **Developer PowerShell for VS** and run:

```powershell
cmake --preset windows-debug
cmake --build --preset windows-debug
ctest --preset windows-debug --no-tests=error
```

### All available presets

```bash
cmake --list-presets
```

---

## ▶️ Run the CLI

- macOS: `./build/macos-debug/bin/tessera`
- Linux: `./build/linux-debug/bin/tessera`
- Windows (PowerShell): `./build/windows-debug/bin/tessera.exe`

Current behavior:

```text
Tessera v0.1.0
Type 'exit' or press Ctrl+D to quit.

> 2 + 2 * 3
= (not implemented yet)
> exit
Bye.
```

The planned v0.1 evaluator will return `8` for `2 + 2 * 3`, `1` for `sin(pi / 2)`, and an error for `1 / 0`.

## Terminal UI (FTXUI)

The debug presets also build `tessera_tui` in the same `bin` directory as
`tessera`. Run it in an interactive terminal. Type an expression and press Enter;
press Esc to quit. The UI acknowledges the input, but it does not calculate a
result until the new evaluator is connected. The regular CLI is unchanged.

For custom builds, enable it with `-DTESSERA_BUILD_TUI=ON`. The first TUI build
fetches the pinned FTXUI source. Pass `-DTESSERA_BUILD_TUI=OFF` to skip it,
including with a debug preset. Release presets still build the plain CLI.

## 🧪 What CI checks

GitHub Actions builds on Linux, macOS, and Windows, runs CTest, and checks that the packaged CLI starts and exits. Linux also runs ASan and UBSan. The current tests do **not** check expression evaluation.

---

## 🗺 Roadmap

- [x] Project skeleton (CMake + presets + CI-ready)
- [ ] **v0.1** — Read, compute, and print math expressions
- [ ] **v0.2** — Matrices and vectors
- [ ] **v0.3** — Graphical interface
- [ ] **v0.4** — Function plotting
- [ ] **v0.5** — Physics module
- [ ] **v0.6** — Complex numbers
- [ ] **v1.0** — Stable public release

---

## 📚 Documentation

- [Technical specification v0.1](docs/TechSpecific%20-%20v0.1.md) — goals and scope
- [Code specification v0.1](docs/Code-Spec-v0.1.md) — design of the expression engine
- [CMake cheatsheet](docs/CMake-Cheatsheet.md) — build commands reference
- [CI and releases](docs/CI-CD.md) — pull request checks and tagged builds
- [FTXUI reference](docs/ftxui/README.md) — terminal UI
- [raylib reference](docs/raylib/README.md) — offline API and examples for a future windowed UI

---

## 🤝 Contributing

Contributions are welcome. Please read [CONTRIBUTING.md](CONTRIBUTING.md) and follow our [Code of Conduct](CODE_OF_CONDUCT.md).

For security issues, see [SECURITY.md](SECURITY.md).

---

## 📄 License

**GNU General Public License v3.0 or later** — see [LICENSE](LICENSE) or <https://www.gnu.org/licenses/gpl-3.0.html>.

```
Copyright (C) 2026 Alexander Sharzhukov
```

This program is free software: you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version.

---

## 👤 Author

**Alexander Sharzhukov**

- Website: [sharzhukov.com](https://sharzhukov.com)
- GitHub: [@Sharzhukov](https://github.com/Sharzhukov)
- Email: [admin@sharzhukov.com](mailto:admin@sharzhukov.com)