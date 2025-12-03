#include "lab_11_1.h"

using namespace std;

// Файл заданий умовою завдання
const char* FILENAME = "t.txt";

/**
 * Функція, яка відповідає за виведення результату.
 * (Виконання вимоги: функції, які шукають, не виводять).
 */
void displayResult(const Position& pos) {
    if (pos.found) {
        cout << "\n===================================================\n";
        cout << "Знайдено ТРЕТЮ крапку (символ '.') у файлі '" << FILENAME << "':\n";
        cout << "Номер рядка (i): " << pos.lineNumber << endl;
        cout << "Номер позиції у рядку (j): " << pos.positionInLine << endl;
        cout << "===================================================\n";
    } else {
        cout << "\nПомилка: Третя крапка у файлі '" << FILENAME << "' не знайдена.\n";
        cout << "Перевірте вміст файлу та його наявність.\n";
    }
}

int main() {
    setlocale(LC_ALL, "uk_UA.UTF-8");

    int choice;

    do {
        cout << "\n=========================================\n";
        cout << "            Пошук 3-ї крапки\n";
        cout << "=========================================\n";
        cout << "1. Створити тестовий файл (для перевірки)\n";
        cout << "2. Знайти позицію третьої крапки (i, j)\n";
        cout << "0. Вийти\n";
        cout << "Введіть ваш вибір: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            choice = -1;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice) {
            case 1:
                createTestFile(FILENAME);
                break;
            case 2: {
                // Виклик функції, яка обчислює та ПОВЕРТАЄ результат
                Position result = findThirdDotPosition(FILENAME);

                // Виведення результату в main
                displayResult(result);
                break;
            }
            case 0:
                cout << "Програма завершує роботу.\n";
                break;
            default:
                cout << "Невірний вибір. Спробуйте знову.\n";
        }
    } while (choice != 0);

    return 0;
}