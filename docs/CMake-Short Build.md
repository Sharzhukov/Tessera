# Быстрый старт: сборка Tessera

Запускай команды из корня репозитория. Нужны **CMake 3.25+**, **Ninja**, **Git** и компилятор с поддержкой **C++17**. При первой конфигурации Debug CMake скачивает Catch2 3.5.2 и FTXUI 6.1.9 из GitHub.

| Платформа | Что установить | Debug-пресет |
|---|---|---|
| macOS | Xcode Command Line Tools (`xcode-select --install`), CMake и Ninja (например, `brew install cmake ninja`) | `macos-debug` |
| Linux | GCC или Clang, CMake, Ninja, Git | `linux-debug` |
| Windows | Visual Studio 2022 или Build Tools с компонентом «Разработка классических приложений на C++», CMake, Ninja, Git. Запусти **Developer PowerShell for VS** с окружением x64. | `windows-debug` |

## Сборка и тесты

Пример для macOS. На Linux или Windows замени имя пресета во **всех трёх** командах на своё:

```bash
cmake --preset macos-debug
cmake --build --preset macos-debug
ctest --preset macos-debug --no-tests=error
```

## Запуск

| Платформа | Обычная консоль | Терминальный интерфейс FTXUI |
|---|---|---|
| macOS | `./build/macos-debug/bin/tessera` | `./build/macos-debug/bin/tessera_tui` |
| Linux | `./build/linux-debug/bin/tessera` | `./build/linux-debug/bin/tessera_tui` |
| Windows (PowerShell) | `./build/windows-debug/bin/tessera.exe` | `./build/windows-debug/bin/tessera_tui.exe` |

В обычной консоли введи `exit` для выхода. В FTXUI вводи выражение в интерактивном терминале: **Enter** отправляет строку, **Esc** закрывает интерфейс. Пока **ни один интерфейс не вычисляет выражения**. FTXUI подтверждает ввод, а CLI выводит `= (not implemented yet)`.

Чтобы собрать только обычную консоль без загрузки FTXUI и Catch2, отключи TUI и тесты. Например, на macOS:

```bash
cmake --preset macos-debug -DTESSERA_BUILD_TUI=OFF -DTESSERA_BUILD_TESTS=OFF
cmake --build --preset macos-debug --target tessera
```

Чтобы вернуть исходные настройки этого пресета, выполни `cmake --preset macos-debug --fresh` и собери заново.

Дальше: [шпаргалка CMake](CMake-Cheatsheet.md) · [CI и релизы](CI-CD.md) · [спецификация v0.1](TechSpecific%20-%20v0.1.md).

Полный справочник по библиотеке: [FTXUI 6.1.9](ftxui/README.md).

## Мини-демо legacy sandbox с FTXUI

Debug-пресеты также собирают `tessera_sandbox_tui`, если включены sandbox,
ядро, legacy и FTXUI. В отличие от основного `tessera_tui`, это демо уже
вычисляет выражения через старый парсер, показывает токены и результат.
Например, на macOS:

```bash
cmake --preset macos-debug
cmake --build --preset macos-debug --target tessera_sandbox_tui
./build/macos-debug/bin/tessera_sandbox_tui
```

Попробуй `(2 + 3) * 4`, нажми **Enter** и посмотри результат и токены.
**Esc** закрывает демо. Поддерживаются числа, скобки и бинарные
`+ - * / ^`. Обычный `tessera_sandbox` и новый парсер не изменились.
На Linux подставь `linux-debug`, на Windows — `windows-debug` и расширение `.exe`.
