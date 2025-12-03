#include "gtest/gtest.h"
#include "lab_11_1.h" // Підключаємо наш код, який тестуємо
#include <fstream>
#include <cstdio>      // Для std::remove
#include <string>

// Константа для імені тимчасового файлу, що використовується у тестах
const char* TEST_FILENAME = "test_file.tmp";

// Допоміжна функція для створення тестового файлу з потрібним вмістом
void create_test_file(const char* filename, const std::string& content) {
    std::ofstream ofs(filename);
    ofs << content;
    ofs.close();
}

// Функція для видалення тимчасового файлу після тесту
void remove_test_file(const char* filename) {
    std::remove(filename);
}

// =========================================================================
// ТЕСТОВІ ВИПАДКИ (Група називається UnitTestDot)
// =========================================================================

// Тест 1: Звичайна робота. Третя крапка у другому рядку.
TEST(UnitTestDot, FindsThirdDotInSecondLine) {
    // Крапка 1: (1, 28)
    // Крапка 2: (2, 21)
    // Крапка 3: (2, 29) <--- Ціль
    const std::string content =
        "Це перший рядок. Перша тут.\n"
        "Це другий рядок. Друга. Третя.\n";

    create_test_file(TEST_FILENAME, content);

    Position result = findThirdDotPosition(TEST_FILENAME);

    ASSERT_TRUE(result.found);
    EXPECT_EQ(2, result.lineNumber);
    EXPECT_EQ(29, result.positionInLine);

    remove_test_file(TEST_FILENAME);
}

// Тест 2: Третя крапка у третьому рядку (коли кожний рядок містить лише одну крапку).
TEST(UnitTestDot, FindsThirdDotInThirdLine) {
    // Крапка 1: (1, 9)
    // Крапка 2: (2, 9)
    // Крапка 3: (3, 9) <--- Ціль
    const std::string content =
        "Крапка 1.\n"
        "Крапка 2.\n"
        "Крапка 3.\n"
        "Крапка 4.\n";

    create_test_file(TEST_FILENAME, content);

    Position result = findThirdDotPosition(TEST_FILENAME);

    ASSERT_TRUE(result.found);
    EXPECT_EQ(3, result.lineNumber);
    EXPECT_EQ(15, result.positionInLine);

    remove_test_file(TEST_FILENAME);
}

// Тест 3: Недостатньо крапок (помилковий випадок).
TEST(UnitTestDot, NotEnoughDotsReturnsNotFound) {
    const std::string content =
        "Тут лише одна крапка.\n"
        "А тут друга?";

    create_test_file(TEST_FILENAME, content);

    Position result = findThirdDotPosition(TEST_FILENAME);

    ASSERT_FALSE(result.found); // Очікуємо, що крапка не буде знайдена
    EXPECT_EQ(-1, result.lineNumber);

    remove_test_file(TEST_FILENAME);
}

// Тест 4: Файл порожній.
TEST(UnitTestDot, EmptyFileReturnsNotFound) {
    const std::string content = "";

    create_test_file(TEST_FILENAME, content);

    Position result = findThirdDotPosition(TEST_FILENAME);

    ASSERT_FALSE(result.found);

    remove_test_file(TEST_FILENAME);
}

// Тест 5: Всі три крапки в одному рядку.
TEST(UnitTestDot, AllThreeDotsInOneLine) {
    // Крапка 3: (1, 15) <--- Ціль
    const std::string content =
        "Тут. Всі. Три. Крапки.";

    create_test_file(TEST_FILENAME, content);

    Position result = findThirdDotPosition(TEST_FILENAME);

    ASSERT_TRUE(result.found);
    EXPECT_EQ(1, result.lineNumber);
    EXPECT_EQ(23, result.positionInLine);

    remove_test_file(TEST_FILENAME);
}