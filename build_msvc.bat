@echo off
REM Альтернатива: MSVC cl/link (если установлен Visual Studio)
REM Основной скрипт по заданию — build.bat (g++)

setlocal
cd /d "%~dp0"

where cl >nul 2>&1
if errorlevel 1 (
    echo cl.exe not found. Open "x64 Native Tools Command Prompt for VS" and run this script.
    exit /b 1
)

set INC=-Iinclude
set SRC=src\ChessPiece.cpp src\SlidingPiece.cpp src\JumpingPiece.cpp src\Rook.cpp src\Bishop.cpp src\Knight.cpp src\Queen.cpp src\King.cpp src\Pawn.cpp

if not exist build\obj_static mkdir build\obj_static
if not exist build\obj_dynamic mkdir build\obj_dynamic
if not exist build\static mkdir build\static
if not exist build\dynamic mkdir build\dynamic
if not exist build\bin mkdir build\bin

echo === Static lib ===
cl /nologo /EHsc /std:c++17 /c %INC% %SRC% /Fobuild\obj_static\
lib /NOLOGO /OUT:build\static\lab3.lib build\obj_static\*.obj

echo === Dynamic lib ===
cl /nologo /EHsc /std:c++17 /c %INC% /DLAB3_BUILD_DLL %SRC% /Fobuild\obj_dynamic\
link /NOLOGO /DLL /OUT:build\dynamic\lab3.dll build\obj_dynamic\*.obj /IMPLIB:build\dynamic\lab3.lib

echo === test_static ===
cl /nologo /EHsc /std:c++17 %INC% client\client_tests.cpp tests\main_static.cpp /Febuild\bin\test_static.exe /link build\static\lab3.lib

echo === test_dynamic ===
cl /nologo /EHsc /std:c++17 %INC% /DLAB3_USE_DLL client\client_tests.cpp tests\main_dynamic.cpp /Febuild\bin\test_dynamic.exe /link build\dynamic\lab3.lib
copy /Y build\dynamic\lab3.dll build\bin\ >nul

build\bin\test_static.exe
build\bin\test_dynamic.exe
endlocal
