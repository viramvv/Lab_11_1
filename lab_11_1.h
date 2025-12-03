#ifndef LAB_11_1_H
#define LAB_11_1_H

#include <iostream>
#include <fstream>
#include <limits>
#include <string>

// Структура для зберігання знайдених координат
struct Position {
    int lineNumber = -1;       // Номер рядка (i), нумерація з 1
    int positionInLine = -1;   // Позиція у рядку (j), нумерація з 1
    bool found = false;        // Прапорець, чи знайдено цільовий символ
};

/**
 * Шукає позицію (i, j) третьої крапки у текстовому файлі.
 * (Повертає результат, а не виводить його на консоль).
 *
 * @param filename Ім'я текстового файлу.
 * @return Position - структура з номером рядка та позицією в ньому.
 */
Position findThirdDotPosition(const char* filename);

/**
 * Допоміжна функція для створення тестового файлу 't.txt'.
 * @param filename Ім'я текстового файлу.
 */
void createTestFile(const char* filename);

#endif // LAB_11_1_H