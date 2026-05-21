/**
 * @file main_static.cpp
 * @brief Тестовая программа, линкуемая со статической библиотекой lab3
 */
#include "client_tests.h"

int main() {
    return runClientTests("static: liblab3.a / lab3.lib");
}
