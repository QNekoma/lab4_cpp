/**
 * @file main_dynamic.cpp
 * @brief Тестовая программа, линкуемая с динамической библиотекой lab3.dll
 */
#include "client_tests.h"

int main() {
    return runClientTests("dynamic: lab3.dll + import lab3.lib");
}
