@echo off
REM Лабораторная 4: ручная сборка через g++ (без CMake/make/ninja)
REM Требование: https://aleksandr-003.github.io/labs/OOP/Labs1_4.html

setlocal
cd /d "%~dp0"

set CXX=g++
set CXXFLAGS=-std=c++17 -Wall -Wextra -Iinclude -Iclient
set LIB_SRC=src\ChessPiece.cpp src\SlidingPiece.cpp src\JumpingPiece.cpp src\Rook.cpp src\Bishop.cpp src\Knight.cpp src\Queen.cpp src\King.cpp src\Pawn.cpp

if exist build rmdir /s /q build
mkdir build\obj_lib_static build\obj_lib_dynamic build\obj_client_static build\obj_client_dynamic
mkdir build\static build\dynamic build\bin

echo === 1. Object files for static library ===
for %%F in (%LIB_SRC%) do (
    %CXX% %CXXFLAGS% -c %%F -o build\obj_lib_static\%%~nF.o
)

echo === 2. Static library liblab3.a (Windows: lab3.lib — копия для MSVC-имени) ===
ar rcs build\static\liblab3.a build\obj_lib_static\*.o
copy /Y build\static\liblab3.a build\static\lab3.lib >nul

echo === 3. Object files for dynamic library ===
for %%F in (%LIB_SRC%) do (
    %CXX% %CXXFLAGS% -DLAB3_BUILD_DLL -c %%F -o build\obj_lib_dynamic\%%~nF.o
)

echo === 4. Dynamic library lab3.dll + import lab3.lib ===
%CXX% -shared -o build\dynamic\lab3.dll build\obj_lib_dynamic\*.o -Wl,--out-implib,build\dynamic\lab3.lib
if errorlevel 1 exit /b 1

echo === 5. Test program (static link) ===
%CXX% %CXXFLAGS% -c client\client_tests.cpp -o build\obj_client_static\client_tests.o
%CXX% %CXXFLAGS% -c tests\main_static.cpp -o build\obj_client_static\main_static.o
%CXX% -o build\bin\test_static.exe build\obj_client_static\client_tests.o build\obj_client_static\main_static.o -Lbuild\static -llab3
if errorlevel 1 exit /b 1

echo === 6. Test program (dynamic link) ===
%CXX% %CXXFLAGS% -DLAB3_USE_DLL -c client\client_tests.cpp -o build\obj_client_dynamic\client_tests.o
%CXX% %CXXFLAGS% -c tests\main_dynamic.cpp -o build\obj_client_dynamic\main_dynamic.o
%CXX% -o build\bin\test_dynamic.exe build\obj_client_dynamic\client_tests.o build\obj_client_dynamic\main_dynamic.o -Lbuild\dynamic -llab3
if errorlevel 1 exit /b 1
copy /Y build\dynamic\lab3.dll build\bin\ >nul

echo.
echo === Build complete ===
echo   build\static\liblab3.a
echo   build\static\lab3.lib
echo   build\dynamic\lab3.dll
echo   build\dynamic\lab3.lib  (import)
echo   build\bin\test_static.exe
echo   build\bin\test_dynamic.exe
echo.
echo Running tests...
build\bin\test_static.exe
if errorlevel 1 exit /b 1
echo.
build\bin\test_dynamic.exe
if errorlevel 1 exit /b 1

endlocal
