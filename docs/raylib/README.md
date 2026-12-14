# raylib 6.2 для Tessera

raylib рисует в отдельном окне и даёт доступ к клавиатуре и мыши.
В отличие от FTXUI, это не интерфейс внутри терминала. В Tessera raylib
пока **не подключена**: справочник нужен для экспериментов с будущим
графическим интерфейсом. Эта папка не меняет зависимости и сборку проекта.

## Справочник

- [Скачать офлайн-архив (68 КиБ)](raylib-6.2-reference.zip). Внутри:
  `raylib_api.txt` с 619 публичными функциями и описаниями, `raylib.h`
  с точными сигнатурами, типами и константами, а также шесть примеров на C.
  Файлы взяты из [релиза 6.2](https://github.com/raysan5/raylib/releases/tag/6.2).
- [Официальная шпаргалка raylib 6.2 (PDF)](https://www.raylib.com/cheatsheet/raylib_cheatsheet_v6.2.pdf).
- [Все примеры 6.2](https://github.com/raysan5/raylib/tree/02566453880e06bec97f5b8160fa6fe1e98397ca/examples).
- [FTXUI в Tessera](../ftxui/README.md), если нужен именно терминальный UI.

## В каком порядке смотреть примеры

| Задача | Пример | Что изучить |
|---|---|---|
| Открыть окно | [core_basic_window.c](https://github.com/raysan5/raylib/blob/02566453880e06bec97f5b8160fa6fe1e98397ca/examples/core/core_basic_window.c) | `InitWindow`, цикл `WindowShouldClose`, `BeginDrawing` / `EndDrawing`, `CloseWindow`. |
| Реагировать на клавиши | [core_input_keys.c](https://github.com/raysan5/raylib/blob/02566453880e06bec97f5b8160fa6fe1e98397ca/examples/core/core_input_keys.c) | Движение при удержании через `IsKeyDown`. Для разового действия, например отправки формулы, нужен `IsKeyPressed`. |
| Нарисовать панели и текст | [shapes_basic_shapes.c](https://github.com/raysan5/raylib/blob/02566453880e06bec97f5b8160fa6fe1e98397ca/examples/shapes/shapes_basic_shapes.c) | Прямоугольники, линии, подписи и экранные координаты. |
| Сделать поле ввода | [text_input_box.c](https://github.com/raysan5/raylib/blob/02566453880e06bec97f5b8160fa6fe1e98397ca/examples/text/text_input_box.c) | `GetCharPressed`, буфер ввода, удаление символов. Это простой пример, не готовое Unicode-поле. |
| Показать график | [core_2d_camera.c](https://github.com/raysan5/raylib/blob/02566453880e06bec97f5b8160fa6fe1e98397ca/examples/core/core_2d_camera.c) | `Camera2D`, `BeginMode2D`, панорамирование и масштаб. |
| Посмотреть 3D позже | [core_3d_camera_mode.c](https://github.com/raysan5/raylib/blob/02566453880e06bec97f5b8160fa6fe1e98397ca/examples/core/core_3d_camera_mode.c) | `Camera3D` и `BeginMode3D`. Для первого окна Tessera не нужны. |

## Что попробовать первым

Сделай отдельное маленькое окно: строка выражения, кнопка «Вычислить» и
область результата. Сначала покажи заглушку, потом подключи общий API ядра.
Интерфейс управляет вводом и рисованием, но не разбирает формулу сам. Когда
ядро начнёт вычислять `f(x)`, добавь отдельное полотно с осями и линиями.

У raylib есть примитивы для отрисовки, но нет готовых текстовых полей и
обычных виджетов. Для первого окна можно нарисовать один контрол вручную.
Если понадобятся готовые кнопки и панели, отдельно посмотри
[raygui](https://github.com/raysan5/raygui).

## Происхождение

Неизменённые файлы из [исходного коммита 6.2](https://github.com/raysan5/raylib/tree/02566453880e06bec97f5b8160fa6fe1e98397ca),
лицензия [zlib/libpng](LICENSE), также внутри ZIP. Для сборки примеров
отдельно нужна установленная библиотека raylib; ZIP не содержит бинарников.

SHA-256 архива: `ef448bc199e03f11bc8017d4061c78fd2f8d0c43858fd3bcf3d9d2984e07982b`.
