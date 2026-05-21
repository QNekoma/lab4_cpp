# Лабораторная работа №4 по ООП — библиотеки (на базе lab3)

Иерархия шахматных фигур из [лаб. №3](../lab3_cpp) собрана в **статическую** и **динамическую** библиотеку `lab3`. Две тестовые программы используют **одинаковый клиентский код** (`client/client_tests.cpp`).

Задание: [Лабораторная работа №4](https://aleksandr-003.github.io/labs/OOP/Labs1_4.html)

## Структура (многофайловая программа)

| Файл | Класс |
|------|--------|
| `include/ChessPiece.h`, `src/ChessPiece.cpp` | `ChessPiece` |
| `include/SlidingPiece.h`, `src/SlidingPiece.cpp` | `SlidingPiece` |
| `include/JumpingPiece.h`, `src/JumpingPiece.cpp` | `JumpingPiece` |
| `include/Rook.h`, `src/Rook.cpp` | `Rook` |
| … | `Bishop`, `Knight`, `Queen`, `King`, `Pawn` |
| `include/Color.h` | `Color` |
| `include/CombinedPiece.h` | `CombinedPiece` |
| `include/Lab3Export.h` | макросы `LAB3_API` для DLL |

## Артефакты сборки

| Тип | Linux | Windows (MinGW) |
|-----|--------|-------------------|
| Статическая | `build/static/liblab3.a` | `build/static/liblab3.a`, `build/static/lab3.lib` |
| Динамическая | `build/dynamic/liblab3.so` | `build/dynamic/lab3.dll` + `build/dynamic/lab3.lib` (import) |
| Тесты | `build/bin/test_static`, `build/bin/test_dynamic` | `build/bin/test_static.exe`, `build/bin/test_dynamic.exe` |

**CMake, make, ninja не используются** — только прямые вызовы `g++` / `ar` / `link`.

## Сборка (Windows, MinGW)

```bat
build.bat
```

## Сборка (Linux)

```bash
chmod +x build.sh
./build.sh
```

## Сборка (MSVC, опционально)

Из «x64 Native Tools Command Prompt»:

```bat
build_msvc.bat
```

## Ручные команды (пример для отчёта)

Статическая библиотека:

```bash
g++ -std=c++17 -Iinclude -c src/ChessPiece.cpp -o ChessPiece.o
# ... остальные .cpp ...
ar rcs liblab3.a *.o
```

Динамическая (Windows):

```bash
g++ -std=c++17 -Iinclude -DLAB3_BUILD_DLL -c src/ChessPiece.cpp -o ChessPiece.o
g++ -shared -o lab3.dll *.o -Wl,--out-implib,lab3.lib
```

Тест со статической линковкой:

```bash
g++ -std=c++17 -Iinclude -Iclient -c client/client_tests.cpp -o client_tests.o
g++ -std=c++17 -Iinclude -Iclient -c tests/main_static.cpp -o main_static.o
g++ -o test_static client_tests.o main_static.o -L. -llab3
```

Тест с динамической (нужен `lab3.dll` рядом с `.exe`):

```bash
g++ -std=c++17 -Iinclude -Iclient -DLAB3_USE_DLL -c client/client_tests.cpp -o client_tests.o
g++ -o test_dynamic client_tests.o main_dynamic.o -L. -llab3
```

## Клиентский код

- `client/client_tests.cpp` — общие тесты (полиморфизм, копирование, исключения и т.д.)
- `tests/main_static.cpp` — только `main()`, вызывает `runClientTests(...)`
- `tests/main_dynamic.cpp` — то же для DLL (`LAB3_USE_DLL` задаётся при компиляции клиента)
