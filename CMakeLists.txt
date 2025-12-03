cmake_minimum_required(VERSION 3.27)
project(Lab_11_1)
set(CMAKE_CXX_STANDARD 17)

# --- Налаштування Google Test ---
find_package(GTest CONFIG REQUIRED)

# Додати виконуваний файл для ОСНОВНОЇ ПРОГРАМИ
add_executable(Lab11_1 main.cpp lab_11_1.cpp)

# --- Додати виконуваний файл для ТЕСТІВ (Виправлено назву файлу) ---
add_executable(test_runner UnitTest.cpp lab_11_1.cpp) # ЗМІНЕНО ТУТ!

# Підключення бібліотек Google Test і вихідного коду програми до тестів
target_link_libraries(test_runner
        GTest::gtest
        GTest::gtest_main
)