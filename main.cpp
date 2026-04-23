#include <iostream>
#include <string>
#include "Money.h"
#include "Exceptions.h"

using namespace std;

// Структура для демонстрації pragma pack
#pragma pack(push, 1)
struct MoneyPacked {
    long h;
    unsigned char k;
};
#pragma pack(pop)

int main() {
    setlocale(LC_ALL, "Ukrainian");

    cout << "Поточна кількість об'єктів: " << Object::getCount() << endl << endl;

    // --- ТЕСТ 1: Перехоплення за ПОСИЛАННЯМ (найкраща практика) ---
    try {
        cout << "[ТЕСТ 1] Спроба: 10 грн, 150 коп (очікуємо нащадка)" << endl;
        Money m(10, 150);
    }
    catch (const InvalidKopekException& e) { // Перехоплення за ПОСИЛАННЯМ
        cout << "-> ПЕРЕХОПЛЕНО ЗА ПОСИЛАННЯМ (const InvalidKopekException&):" << endl;
        cout << "   Повідомлення: " << e.what() << endl;
    }
    cout << "------------------------------------------" << endl;

    // --- ТЕСТ 2: Перехоплення за ЗНАЧЕННЯМ (створюється копія) ---
    try {
        cout << "[ТЕСТ 2] Спроба: -5 грн (очікуємо стандартний виняток)" << endl;
        Money m(-5, 0);
    }
    catch (invalid_argument e) { // Перехоплення за ЗНАЧЕННЯМ
        cout << "-> ПЕРЕХОПЛЕНО ЗА ЗНАЧЕННЯМ (invalid_argument):" << endl;
        cout << "   Повідомлення: " << e.what() << endl;
    }
    cout << "------------------------------------------" << endl;

    // --- ТЕСТ 3: Перехоплення за БАЗОВИМ ТИПОМ (поліморфізм) ---
    try {
        cout << "[ТЕСТ 3] Спроба: помилка у літерному рядку (очікуємо базовий власний тип)" << endl;
        Money m("неправильна_сума");
    }
    catch (const MoneyException& e) { // Перехоплення за БАЗОВИМ ВИНИТКОМ
        cout << "-> ПЕРЕХОПЛЕНО ЧЕРЕЗ БАЗОВИЙ ТИП (const MoneyException&):" << endl;
        cout << "   Повідомлення: " << e.what() << endl;
    }
    cout << "------------------------------------------" << endl;

    // --- ТЕСТ 4: Демонстрація всіх операцій ---
    try {
        cout << "[ТЕСТ 4] Робота з нормальними даними та розмірами" << endl;
        Money a(100, 50);
        Money b("20,30");

        cout << "Сума A: " << a << endl;
        cout << "Сума B: " << b << endl;
        cout << "A - B = " << (a - b) << endl;
        cout << "Чи A >= B? " << (a >= b ? "Так" : "Ні") << endl;

        cout << "Розмір Money: " << sizeof(Money) << " байт" << endl;
        cout << "Розмір Packed: " << sizeof(MoneyPacked) << " байт" << endl;
    }
    catch (...) {
        cout << "Виникла непередбачена помилка!" << endl;
    }

    cout << "------------------------------------------" << endl;
    cout << "Кінцева кількість об'єктів: " << Object::getCount() << endl;

    return 0;
}