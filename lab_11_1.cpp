#include "lab_11_1.h"

using namespace std;

/**
 * Шукає позицію (i, j) третьої крапки у текстовому файлі.
 */
Position findThirdDotPosition(const char* filename) {
    ifstream ifs(filename);
    Position result;

    // Перевірка, чи файл відкрився
    if (!ifs.is_open()) {
        cerr << "Помилка: Не вдалося відкрити файл " << filename << endl;
        return result;
    }

    string line;
    int dotCount = 0;
    int currentLine = 0;
    const int TARGET_DOT = 3;

    // 1. Читання файлу ПОСТРІЧНО
    while (getline(ifs, line)) {
        currentLine++; // Номер рядка (i)

        // 2. Посимвольний перебір поточного рядка
        for (int j = 0; j < line.length(); ++j) {
            if (line[j] == '.') {
                dotCount++;

                // 3. Перевірка умови: третя крапка
                if (dotCount == TARGET_DOT) {
                    result.lineNumber = currentLine;
                    result.positionInLine = j + 1; // +1, оскільки нумерація позицій починається з 1
                    result.found = true;
                    ifs.close();
                    return result; // Повертаємо результат і завершуємо роботу
                }
            }
        }
    }

    // Якщо третю крапку не знайдено, повертаємо found=false
    ifs.close();
    return result;
}

/**
 * Допоміжна функція для створення тестового файлу.
 */
void createTestFile(const char* filename) {
    ofstream ofs(filename);
    if (!ofs.is_open()) {
        cerr << "Помилка: Не вдалося створити файл " << filename << endl;
        return;
    }

    // Створення вмісту, де третя крапка знаходиться у другому рядку.
    ofs << "Це перший рядок. В ньому є одна крапка.\n";
    ofs << "Це другий рядок. Тут друга. А тут третя. Успіх.\n";
    ofs << "Це третій рядок. І тут ще багато.\n";

    cout << "Тестовий файл '" << filename << "' успішно створено.\n";
    ofs.close();
}