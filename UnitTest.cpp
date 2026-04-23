#include <gtest/gtest.h>
#include "Money.h"
#include "Exceptions.h"

// Тест конструкторів та toString
TEST(MoneyTest, ConstructorAndToString) {
    Money m(10, 5);
    EXPECT_EQ(m.toString(), "10,05");
    
    Money m2("20,50");
    EXPECT_EQ(m2.getHryvnia(), 20);
    EXPECT_EQ(m2.getKopek(), 50);
}

// Тест арифметичних операцій
TEST(MoneyTest, ArithmeticOperations) {
    Money a(100, 50);
    Money b(20, 60);
    Money res = a - b;
    EXPECT_EQ(res.toString(), "79,90");
}

// Тест інкрементів
TEST(MoneyTest, IncrementDecrement) {
    Money m(1, 99);
    ++m;
    EXPECT_EQ(m.toString(), "2,00");
    m--;
    EXPECT_EQ(m.toString(), "1,99");
}

// Тест порівняння (всі 6 операцій)
TEST(MoneyTest, Comparisons) {
    Money a(10, 50);
    Money b(10, 50);
    Money c(20, 0);

    EXPECT_TRUE(a == b);
    EXPECT_TRUE(a <= b);
    EXPECT_TRUE(c > a);
    EXPECT_TRUE(a < c);
    EXPECT_FALSE(a != b);
    EXPECT_TRUE(c >= a);
}

// Тестування винятків
TEST(MoneyTest, Exceptions) {
    // Перевірка власного винятку-нащадка
    EXPECT_THROW({
        Money m(10, 150);
    }, InvalidKopekException);

    // Перевірка стандартного винятку
    EXPECT_THROW({
        Money m(-5, 10);
    }, std::invalid_argument);

    // Перевірка базового власного винятку
    EXPECT_THROW({
        Money m("invalid_string");
    }, MoneyException);
}

// Тест лічильника об'єктів
TEST(ObjectTest, Counter) {
    int startCount = Object::getCount();
    {
        Money temp(1, 1);
        EXPECT_EQ(Object::getCount(), startCount + 1);
    }
    EXPECT_EQ(Object::getCount(), startCount);
}