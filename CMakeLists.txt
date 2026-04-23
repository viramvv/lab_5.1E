cmake_minimum_required(VERSION 3.10)
project(MoneyProject)

set(CMAKE_CXX_STANDARD 17)

# Додаємо вихідні файли вашого класу
set(SOURCE_FILES
        Object.cpp
        Money.cpp
)

# Створюємо бібліотеку з логікою (щоб не компілювати двічі)
add_library(MoneyLib ${SOURCE_FILES})

# 1. Основна програма
add_executable(Lab3_3 main.cpp)
target_link_libraries(Lab3_3 MoneyLib)

# 2. Модульні тести (Google Test)
include(FetchContent)
FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/heads/main.zip
)
# Для Windows/MSVC налаштування
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

# Створюємо виконуваний файл для тестів
add_executable(runTests UnitTest.cpp)
target_link_libraries(runTests
        MoneyLib
        gtest_main
)

# Додаємо можливість запуску через 'ctest'
enable_testing()
add_test(NAME AllMoneyTests COMMAND runTests)