/**
 * @file client_tests.h
 * @brief Общий клиентский код тестов (одинаковый для static и dynamic)
 */
#ifndef CLIENT_TESTS_H
#define CLIENT_TESTS_H

/**
 * @brief Запуск всех тестов иерархии фигур
 * @param linkMode Строка с типом линковки (для вывода)
 * @return 0 при успехе, 1 при ошибках
 */
int runClientTests(const char* linkMode);

#endif // CLIENT_TESTS_H
