#include "Money.h"
#include "Exceptions.h"
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <cmath>


void Money::setKopek(unsigned char k) {
    if (k >= 100) throw InvalidKopekException(); // Власний виняток-нащадок
    kopek = k;
}

bool Money::Init(long h, unsigned char k) {
    if (h < 0 || k >= 100) return false;
    hryvnia = h;
    kopek = k;
    return true;
}

void Money::Read() {
    long h;
    int k;
    std::cout << "Введіть суму (гривні[пробіл]копійки): ";
    if (!(std::cin >> h >> k)) {
        throw MoneyException("Помилка введення даних з клавіатури");
    }

    if (h < 0) throw std::invalid_argument("Гривні не можуть бути від'ємними");

    hryvnia = h;
    setKopek((unsigned char)k);
}

void Money::Display() const {
    std::cout << "Поточна сума: " << toString() << " грн" << std::endl;
}

std::string Money::toString() const {
    std::stringstream ss;
    // Форматування: додаємо нуль перед копійками, якщо їх менше 10 (напр. 5,07)
    ss << hryvnia << "," << (kopek < 10 ? "0" : "") << (int)kopek;
    return ss.str();
}


Money::Money() : hryvnia(0), kopek(0) {}

Money::Money(long h, unsigned char k) {
    if (h < 0) throw std::invalid_argument("Гривні не можуть бути від'ємними");
    if (k >= 100) throw InvalidKopekException();
    hryvnia = h;
    kopek = k;
}

Money::Money(const std::string& s) {
    try {
        size_t pos = s.find(',');
        hryvnia = std::stol(s.substr(0, pos));
        if (pos != std::string::npos) {
            int k = std::stoi(s.substr(pos + 1));
            if (k < 0 || k >= 100) throw InvalidKopekException();
            kopek = (unsigned char)k;
        } else {
            kopek = 0;
        }
    } catch (const std::logic_error&) {
        // Перехоплюємо стандартну помилку перетворення рядка і кидаємо власний базовий виняток
        throw MoneyException("Власний базовий виняток: Невірний формат літерного рядка");
    }
}

Money::Money(const Money& other) : hryvnia(other.hryvnia), kopek(other.kopek) {}

// --- ПЕРЕВАНТАЖЕННЯ ОПЕРАЦІЙ (Методи класу) ---

Money& Money::operator = (const Money& other) {
    if (this != &other) {
        hryvnia = other.hryvnia;
        kopek = other.kopek;
    }
    return *this;
}

Money::operator std::string() const {
    return this->toString();
}

// Інкременти/Декременти (зміна на 1 копійку)
Money& Money::operator ++ () {
    if (++kopek >= 100) {
        kopek = 0;
        hryvnia++;
    }
    return *this;
}

Money Money::operator ++ (int) {
    Money tmp(*this);
    ++(*this);
    return tmp;
}

Money& Money::operator -- () {
    if (kopek == 0) {
        if (hryvnia > 0) {
            kopek = 99;
            hryvnia--;
        } else {
            throw MoneyException("Сума не може бути від'ємною після декременту");
        }
    } else {
        kopek--;
    }
    return *this;
}

Money Money::operator -- (int) {
    Money tmp(*this);
    --(*this);
    return tmp;
}

Money& Money::operator -= (const Money& other) {
    long t1 = hryvnia * 100 + kopek;
    long t2 = other.hryvnia * 100 + other.kopek;
    long res = t1 - t2;
    hryvnia = res / 100;
    kopek = (unsigned char)std::abs(res % 100);
    return *this;
}

Money& Money::operator *= (double multiplier) {
    double total = (hryvnia * 100 + kopek) * multiplier;
    hryvnia = (long)(total / 100);
    kopek = (unsigned char)((long)total % 100);
    return *this;
}

// --- ПЕРЕВАНТАЖЕННЯ ОПЕРАЦІЙ (Дружні функції) ---

Money operator - (const Money& a, const Money& b) {
    Money res = a;
    res -= b;
    return res;
}

Money operator * (const Money& a, double multiplier) {
    Money res = a;
    res *= multiplier;
    return res;
}

// ОПЕРАЦІЇ ПОРІВНЯННЯ
bool operator == (const Money& a, const Money& b) {
    return a.hryvnia == b.hryvnia && a.kopek == b.kopek;
}

bool operator != (const Money& a, const Money& b) {
    return !(a == b);
}

bool operator > (const Money& a, const Money& b) {
    if (a.hryvnia > b.hryvnia) return true;
    if (a.hryvnia == b.hryvnia && a.kopek > b.kopek) return true;
    return false;
}

bool operator < (const Money& a, const Money& b) {
    return b > a;
}

bool operator >= (const Money& a, const Money& b) {
    return !(a < b);
}

bool operator <= (const Money& a, const Money& b) {
    return !(a > b);
}

// Введення/Виведення
std::ostream& operator << (std::ostream& out, const Money& m) {
    out << m.toString();
    return out;
}

std::istream& operator >> (std::istream& in, Money& m) {
    long h;
    int k;
    in >> h >> k;
    if (!m.Init(h, (unsigned char)k)) {
        throw InvalidKopekException();
    }
    return in;
}