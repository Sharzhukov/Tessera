# Сборка и компиляция Tessera

Проект использует систему сборки **CMake (версия 3.25 или выше)** и требует компилятор с поддержкой стандарта **C++17**.

## 1. Инструкции по платформам

### macOS (AppleClang)
Убедитесь, что установлены инструменты командной строки Xcode (`xcode-select --install`) и CMake (`brew install cmake`).

```bash
# 1. Конфигурация (Debug-сборка по умолчанию)
cmake -B build

# 2. Компиляция (использует все ядра процессора)
cmake --build build -j $(sysctl -n hw.ncpu)

# 3. Запуск тестов (если включен TESSERA_BUILD_TESTS)
ctest --test-dir build --output-on-failure
```

### Linux (GCC / Clang)
Убедитесь, что установлены `build-essential` (или `clang`), `cmake` и `ninja-build` (опционально, для ускорения сборки).

```bash
# 1. Конфигурация (для максимальной скорости рекомендуется генератор Ninja)
cmake -B build -G Ninja -DCMAKE_BUILD_TYPE=Release

# 2. Компиляция
cmake --build build -j $(nproc)

# 3. Запуск тестов
ctest --test-dir build --output-on-failure
```

### Windows (MSVC / Visual Studio)
Запускайте команды из **Developer Command Prompt for VS** или обычного терминала, если `cmake` и компилятор добавлены в `PATH`.

```powershell
# 1. Конфигурация (генератор Visual Studio является многоконфигурационным)
cmake -B build

# 2. Компиляция (тип сборки указывается на этапе компиляции через --config)
cmake --build build --config Release -j %NUMBER_OF_PROCESSORS%

# 3. Запуск тестов
ctest --test-dir build -C Release --output-on-failure
```
*(Примечание: на Windows в режиме Debug санитайзеры `TESSERA_ENABLE_SANITIZERS` поддерживают только AddressSanitizer `/fsanitize=address`).*

---

## 2. Доступные опции (флаги CMake)

Флаги передаются на этапе конфигурации через `-D<ИМЯ_ФЛАГА>=<ЗНАЧЕНИЕ>` (например: `cmake -B build -DTESSERA_BUILD_LEGACY=OFF`).

| Флаг CMake | По умолчанию | Описание |
| :--- | :---: | :--- |
| `CMAKE_BUILD_TYPE` | `Debug` | Тип сборки (`Debug`, `Release`, `RelWithDebInfo`, `MinSizeRel`). Игнорируется многоконфигурационными генераторами (Visual Studio, Xcode). |
| `TESSERA_BUILD_LIBRARY` | `ON` | Собирать основную библиотеку `TesseraCore`. |
| `TESSERA_BUILD_APP` | `ON` | Собирать основное консольное приложение (`app/`). |
| `TESSERA_BUILD_SANDBOX` | `ON` | Собирать песочницу для экспериментов (`sandbox/`). |
| `TESSERA_BUILD_TESTS` | `ON` | Собирать модульные тесты (`tests/`). |
| `TESSERA_BUILD_LEGACY` | `ON` | Включать устаревшие версии API (`legacy_v1` и т.д.) в сборку библиотеки. |
| `TESSERA_WARNINGS_AS_ERRORS` | `OFF` | Трактовать все предупреждения компилятора как ошибки (`-Werror` / `/WX`). Рекомендуется включать в CI. |
| `TESSERA_ENABLE_SANITIZERS` | `OFF` | Включить AddressSanitizer и UndefinedBehaviorSanitizer для отлова утечек памяти и UB. |
| `BUILD_SHARED_LIBS` | `OFF` | Собирать динамическую библиотеку (`.dylib` / `.so` / `.dll`) вместо статической (`.a` / `.lib`). |

---

## 3. Цели сборки (Targets)

Вы можете собирать не весь проект целиком, а только нужную цель с помощью флага `--target`:

```bash
cmake --build build --target <ИМЯ_ТАРГЕТА>
```

* **`TesseraCore`** (алиас **`Tessera::Core`**) — ядро парсера и вычислителя (статическая или динамическая библиотека).
* **`copy_compile_commands`** — служебный таргет, автоматически копирующий `compile_commands.json` из папки сборки в корень проекта для работы автодополнения и анализаторов (`clangd`, IntelliSense).
* *Таргеты из поддиректорий* (имена зависят от ваших файлов в `app/CMakeLists.txt`, `sandbox/CMakeLists.txt` и `tests/CMakeLists.txt`).

---

## 4. Установка в систему (Install)

Если вы хотите установить библиотеку и заголовочные файлы для использования в других проектах через `find_package(Tessera REQUIRED)`:

```bash
# Установка в стандартный системный путь (может потребоваться sudo) или в локальную папку через --prefix
cmake --install build --prefix ./install
```
