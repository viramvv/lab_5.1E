#pragma once
#include "Object.h"
#include <string>
#include <iostream>

class Money : public Object {
    long hryvnia;
    unsigned char kopek; 

public:
    // Конструктори
    Money();
    Money(long h, unsigned char k);
    Money(const std::string& s); // Ініціалізація літерним рядком
    Money(const Money& other);   // Конструктор копіювання

    // Методи доступу
    void setHryvnia(long h) { hryvnia = h; }
    void setKopek(unsigned char k);
    long getHryvnia() const { return hryvnia; }
    unsigned char getKopek() const { return kopek; }

    bool Init(long h, unsigned char k);
    void Read();
    void Display() const;
    std::string toString() const;

    // Перевантаження операторів (Методи класу - згідно з таблицею)
    Money& operator = (const Money&);
    operator std::string() const;
    
    Money& operator ++ ();
    Money operator ++ (int);
    Money& operator -- ();
    Money operator -- (int);

    Money& operator -= (const Money&);
    Money& operator *= (double multiplier);

    friend Money operator - (const Money&, const Money&);
    friend Money operator * (const Money&, double multiplier);
    
    friend bool operator == (const Money&, const Money&);
    friend bool operator != (const Money&, const Money&);
    friend bool operator > (const Money&, const Money&);
    friend bool operator < (const Money&, const Money&);
    friend bool operator >= (const Money&, const Money&); // Додано
    friend bool operator <= (const Money&, const Money&); // Додано

    // Введення/виведення
    friend std::ostream& operator << (std::ostream& out, const Money& m);
    friend std::istream& operator >> (std::istream& in, Money& m);
};