#include "task.h"
#include <cstdlib>
#include <ctime>
#include <limits>

void printMenu() {
    std::cout << "\n========== МЕНЮ ПРОГРАММЫ ==========\n";
    std::cout << "1. Задание 1 (конструкторы и методы)\n";
    std::cout << "2. Задание 2 (унарные операции и приведение типов)\n";
    std::cout << "3. Задание 3 (бинарные операции <, >)\n";
    std::cout << "0. Выход\n";
    std::cout << "=====================================\n";
    std::cout << "Выберите пункт: ";
}

int getMenuChoice() {
    int choice;
    while (!(std::cin >> choice)) {
        std::cout << "Ошибка! Введите число (0-3): ";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    return choice;
}

int main() {
    srand(time(NULL));
    
    int choice;
    do {
        printMenu();
        choice = getMenuChoice();
        
        switch (choice) {
            case 1:
                task1();
                break;
            case 2:
                task2();
                break;
            case 3:
                task3();
                break;
            case 0:
                std::cout << "До свидания!\n";
                break;
            default:
                std::cout << "Неверный выбор! Попробуйте снова (0-3).\n";
        }
    } while (choice != 0);
    
    return 0;
}