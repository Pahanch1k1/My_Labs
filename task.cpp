#include "task.h"
#include <fstream>
#include <cstdlib>
#include <ctime>
#include <limits>
#include <sstream>

// ========== КОНСТРУКТОРЫ ==========

Triangle::Triangle() : sideA(3), sideB(4), sideC(5) {}

Triangle::Triangle(double a, double b, double c) : sideA(a), sideB(b), sideC(c) {
    if (a <= 0 || b <= 0 || c <= 0 || a + b <= c || a + c <= b || b + c <= a) {
        sideA = 0;
        sideB = 0;
        sideC = 0;
    }
}

Triangle::Triangle(const Triangle& other) 
    : sideA(other.sideA), sideB(other.sideB), sideC(other.sideC) {}

// ========== ДЕСТРУКТОР ==========
Triangle::~Triangle() {}

// ========== ГЕТТЕРЫ ==========
double Triangle::getSideA() const { return sideA; }
double Triangle::getSideB() const { return sideB; }
double Triangle::getSideC() const { return sideC; }

// ========== МЕТОДЫ ==========
bool Triangle::exists() const {
    return (sideA > 0 && sideB > 0 && sideC > 0 &&
            sideA + sideB > sideC &&
            sideA + sideC > sideB &&
            sideB + sideC > sideA);
}

double Triangle::getPerimeter() const {
    if (!exists()) return -1;
    return sideA + sideB + sideC;
}

double Triangle::getArea() const {
    if (!exists()) return -1;
    double p = getPerimeter() / 2.0;
    return sqrt(p * (p - sideA) * (p - sideB) * (p - sideC));
}

// ========== УНАРНЫЕ ОПЕРАЦИИ ==========
double Triangle::operator-() const {
    return getArea();
}

// ========== ОПЕРАЦИИ ПРИВЕДЕНИЯ ТИПА ==========
Triangle::operator double() const {
    return getPerimeter();
}

Triangle::operator bool() const {
    return exists();
}

// ========== БИНАРНЫЕ ОПЕРАЦИИ ==========
bool Triangle::operator<(const Triangle& t) const {
    return getArea() < t.getArea();
}

bool Triangle::operator>(const Triangle& t) const {
    return getArea() > t.getArea();
}

// ========== ПЕРЕГРУЗКА ОПЕРАТОРА ВЫВОДА ==========
std::ostream& operator<<(std::ostream& os, const Triangle& t) {
    os << "Triangle(" << t.sideA << ", " << t.sideB << ", " << t.sideC << ")";
    return os;
}

// ========== ФУНКЦИИ ЗАЩИТЫ ВВОДА ==========

void clearInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

int getIntInput() {
    int value;
    while (!(std::cin >> value)) {
        std::cout << "Ошибка! Введите целое число: ";
        clearInput();
    }
    return value;
}

double getDoubleInput() {
    double value;
    while (!(std::cin >> value)) {
        std::cout << "Ошибка! Введите число: ";
        clearInput();
    }
    return value;
}

// ========== ВСПОМОГАТЕЛЬНЫЕ ФУНКЦИИ ==========

void fillMethodMenu() {
    std::cout << "\n--- Способ заполнения ---\n";
    std::cout << "1. С клавиатуры\n";
    std::cout << "2. Случайными числами\n";
    std::cout << "3. Из файла\n";
    std::cout << "Выберите способ: ";
}

void fillTriangleFromKeyboard(Triangle& t) {
    double a, b, c;
    std::cout << "Введите три стороны треугольника: ";
    
    a = getDoubleInput();
    b = getDoubleInput();
    c = getDoubleInput();
    
    t = Triangle(a, b, c);
}

void fillTriangleRandom(Triangle& t) {
    double a = rand() % 20 + 1;
    double b = rand() % 20 + 1;
    double c = rand() % 20 + 1;
    
    if (a + b <= c) c = a + b - 0.5;
    if (a + c <= b) b = a + c - 0.5;
    if (b + c <= a) a = b + c - 0.5;
    
    t = Triangle(a, b, c);
    std::cout << "Сгенерированный треугольник: " << t << std::endl;
}

void fillTriangleFromFile(Triangle& t, const std::string& filename) {
    std::ifstream file(filename.c_str());
    if (!file.is_open()) {
        std::cout << "Не удалось открыть файл!" << std::endl;
        return;
    }
    double a, b, c;
    file >> a >> b >> c;
    file.close();
    t = Triangle(a, b, c);
}

// ========== ЗАДАНИЕ 1 ==========
void task1() {
    std::cout << "\n=== ЗАДАНИЕ 1 ===\n";
    std::cout << "Демонстрация конструкторов и методов\n";
    
    // Конструктор по умолчанию
    Triangle t1;
    std::cout << "\n1. Конструктор по умолчанию: " << t1 << std::endl;
    std::cout << "   Существует: " << (t1.exists() ? "Да" : "Нет") << std::endl;
    std::cout << "   Периметр: " << t1.getPerimeter() << std::endl;
    std::cout << "   Площадь: " << t1.getArea() << std::endl;
    
    // Конструктор с параметрами
    Triangle t2(5, 5, 5);
    std::cout << "\n2. Конструктор с параметрами (5,5,5): " << t2 << std::endl;
    std::cout << "   Существует: " << (t2.exists() ? "Да" : "Нет") << std::endl;
    std::cout << "   Периметр: " << t2.getPerimeter() << std::endl;
    std::cout << "   Площадь: " << t2.getArea() << std::endl;
    
    // Конструктор копирования
    Triangle t3(t2);
    std::cout << "\n3. Конструктор копирования (копия t2): " << t3 << std::endl;
    
    // Пользовательский ввод
    Triangle t4;
    int choice;
    fillMethodMenu();
    choice = getIntInput();
    
    switch (choice) {
        case 1:
            fillTriangleFromKeyboard(t4);
            break;
        case 2:
            fillTriangleRandom(t4);
            break;
        case 3: {
            std::string filename;
            std::cout << "Введите имя файла: ";
            std::cin >> filename;
            fillTriangleFromFile(t4, filename);
            break;
        }
        default:
            std::cout << "Неверный выбор!\n";
            return;
    }
    
    std::cout << "\n4. Пользовательский треугольник: " << t4 << std::endl;
    std::cout << "   Существует: " << (t4.exists() ? "Да" : "Нет") << std::endl;
    if (t4.exists()) {
        std::cout << "   Периметр: " << t4.getPerimeter() << std::endl;
        std::cout << "   Площадь: " << t4.getArea() << std::endl;
    }
}

// ========== ЗАДАНИЕ 2 ==========
void task2() {
    std::cout << "\n=== ЗАДАНИЕ 2 ===\n";
    std::cout << "Демонстрация унарных операций и операций приведения типа\n";
    
    Triangle t;
    int choice;
    fillMethodMenu();
    choice = getIntInput();
    
    switch (choice) {
        case 1:
            fillTriangleFromKeyboard(t);
            break;
        case 2:
            fillTriangleRandom(t);
            break;
        case 3: {
            std::string filename;
            std::cout << "Введите имя файла: ";
            std::cin >> filename;
            fillTriangleFromFile(t, filename);
            break;
        }
        default:
            std::cout << "Неверный выбор!\n";
            return;
    }
    
    std::cout << "\nИсходный треугольник: " << t << std::endl;
    
    if (t.exists()) {
        // Унарная операция -
        double area = -t;
        std::cout << "\n--- Унарная операция - ---\n";
        std::cout << "Площадь (operator-): " << area << std::endl;
        
        // Операции приведения типа
        std::cout << "\n--- Операции приведения типа ---\n";
        
        // Неявное приведение к double (периметр)
        double perimeter = t;
        std::cout << "Неявное приведение к double (периметр): " << perimeter << std::endl;
        
        // Явное приведение к bool
        bool exists = static_cast<bool>(t);
        std::cout << "Явное приведение к bool (существует): " << (exists ? "Да" : "Нет") << std::endl;
    } else {
        std::cout << "\nТреугольник не существует!" << std::endl;
    }
}

// ========== ЗАДАНИЕ 3 ==========
void task3() {
    std::cout << "\n=== ЗАДАНИЕ 3 ===\n";
    std::cout << "Демонстрация бинарных операций (<, >)\n";
    
    Triangle t1, t2;
    
    std::cout << "\n--- Первый треугольник ---\n";
    int choice;
    fillMethodMenu();
    choice = getIntInput();
    
    switch (choice) {
        case 1:
            fillTriangleFromKeyboard(t1);
            break;
        case 2:
            fillTriangleRandom(t1);
            break;
        case 3: {
            std::string filename;
            std::cout << "Введите имя файла: ";
            std::cin >> filename;
            fillTriangleFromFile(t1, filename);
            break;
        }
        default:
            std::cout << "Неверный выбор!\n";
            return;
    }
    
    std::cout << "\n--- Второй треугольник ---\n";
    fillMethodMenu();
    choice = getIntInput();
    
    switch (choice) {
        case 1:
            fillTriangleFromKeyboard(t2);
            break;
        case 2:
            fillTriangleRandom(t2);
            break;
        case 3: {
            std::string filename;
            std::cout << "Введите имя файла: ";
            std::cin >> filename;
            fillTriangleFromFile(t2, filename);
            break;
        }
        default:
            std::cout << "Неверный выбор!\n";
            return;
    }
    
    std::cout << "\nПервый треугольник: " << t1 << std::endl;
    std::cout << "Площадь первого: " << t1.getArea() << std::endl;
    std::cout << "\nВторой треугольник: " << t2 << std::endl;
    std::cout << "Площадь второго: " << t2.getArea() << std::endl;
    
    if (t1.exists() && t2.exists()) {
        std::cout << "\n--- Результаты сравнения ---\n";
        std::cout << "t1 < t2 (площадь первого меньше площади второго): " << (t1 < t2 ? "true" : "false") << std::endl;
        std::cout << "t1 > t2 (площадь первого больше площади второго): " << (t1 > t2 ? "true" : "false") << std::endl;
    } else {
        std::cout << "\nОдин из треугольников не существует!\n";
    }
}