#pragma once
class Object {
    static int count; // Статичний лічильник усіх об'єктів
public:
    Object() { count++; }
    virtual ~Object() { count--; }
    static int getCount() { return count; }
};
