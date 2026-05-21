#!/bin/bash
# Лабораторная 4: ручная сборка через g++/clang++ (без CMake/make/ninja)
set -e
cd "$(dirname "$0")"

CXX=${CXX:-g++}
CXXFLAGS="-std=c++17 -Wall -Wextra -Iinclude -Iclient"
LIB_SRC="src/ChessPiece.cpp src/SlidingPiece.cpp src/JumpingPiece.cpp \
         src/Rook.cpp src/Bishop.cpp src/Knight.cpp src/Queen.cpp src/King.cpp src/Pawn.cpp"

mkdir -p build/obj_static build/obj_dynamic build/static build/dynamic build/bin

echo "=== 1. Static library ==="
for f in $LIB_SRC; do
    base=$(basename "$f" .cpp)
    $CXX $CXXFLAGS -c "$f" -o "build/obj_static/${base}.o"
done
ar rcs build/static/liblab3.a build/obj_static/*.o

echo "=== 2. Dynamic library ==="
for f in $LIB_SRC; do
    base=$(basename "$f" .cpp)
    $CXX $CXXFLAGS -DLAB3_BUILD_DLL -c "$f" -o "build/obj_dynamic/${base}.o"
done
$CXX -shared -o build/dynamic/liblab3.so build/obj_dynamic/*.o \
    -Wl,-soname,liblab3.so

echo "=== 3. test_static ==="
$CXX $CXXFLAGS -c client/client_tests.cpp -o build/obj_static/client_tests.o
$CXX $CXXFLAGS -c tests/main_static.cpp -o build/obj_static/main_static.o
$CXX -o build/bin/test_static build/obj_static/client_tests.o build/obj_static/main_static.o \
    -Lbuild/static -llab3

echo "=== 4. test_dynamic ==="
$CXX $CXXFLAGS -DLAB3_USE_DLL -c client/client_tests.cpp -o build/obj_dynamic/client_tests.o
$CXX $CXXFLAGS -c tests/main_dynamic.cpp -o build/obj_dynamic/main_dynamic.o
$CXX -o build/bin/test_dynamic build/obj_dynamic/client_tests.o build/obj_dynamic/main_dynamic.o \
    -Lbuild/dynamic -llab3 -Wl,-rpath,'$ORIGIN/../dynamic'
cp build/dynamic/liblab3.so build/bin/

echo "=== Done ==="
build/bin/test_static
echo
build/bin/test_dynamic
