#ifndef TASK_H
#define TASK_H

#include <iostream>
#include <cmath>
#include <string>

// ========== КЛАСС TRIANGLE ==========
class Triangle {
private:
    double sideA;
    double sideB;
    double sideC;

public:
    // ========== КОНСТРУКТОРЫ ==========
    Triangle();
    Triangle(double a, double b, double c);
    Triangle(const Triangle& other);

    // ========== ДЕСТРУКТОР ==========
    ~Triangle();

    // ========== ГЕТТЕРЫ ==========
    double getSideA() const;
    double getSideB() const;
    double getSideC() const;

    // ========== МЕТОДЫ ==========
    bool exists() const;
    double getArea() const;
    double getPerimeter() const;

    // ========== УНАРНЫЕ ОПЕРАЦИИ ==========
    double operator-() const;

    // ========== ОПЕРАЦИИ ПРИВЕДЕНИЯ ТИПА ==========
    operator double() const;
    explicit operator bool() const;

    // ========== БИНАРНЫЕ ОПЕРАЦИИ ==========
    bool operator<(const Triangle& t) const;
    bool operator>(const Triangle& t) const;

    // ========== ПЕРЕГРУЗКА ОПЕРАТОРА ВЫВОДА ==========
    friend std::ostream& operator<<(std::ostream& os, const Triangle& t);
};

// ========== ВСПОМОГАТЕЛЬНЫЕ ФУНКЦИИ ==========
void fillMethodMenu();
int getIntInput();
double getDoubleInput();
void clearInput();
void fillTriangleFromKeyboard(Triangle& t);
void fillTriangleRandom(Triangle& t);
void fillTriangleFromFile(Triangle& t, const std::string& filename);

// ========== ЗАДАНИЯ ==========
void task1();
void task2();
void task3();

#endif