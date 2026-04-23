#pragma once
#include <exception>
#include <string>

// Базовий власний виняток для роботи з грошима
class MoneyException : public std::exception {
protected:
    std::string message;
public:
    MoneyException(const std::string& msg) : message(msg) {}
    // Перевизначення методу what() для виведення повідомлення
    virtual const char* what() const noexcept override {
        return message.c_str();
    }
};

// Нащадок власного винятку - специфічна помилка для копійок
class InvalidKopekException : public MoneyException {
public:
    InvalidKopekException() : MoneyException("Власний виняток-нащадок: Копійки мають бути в діапазоні 0..99!") {}
};