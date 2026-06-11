#include "task.h"
#include <cstdlib>
#include <ctime>
#include <limits>

int getIntInput() {
    int value;
    while (!(std::cin >> value)) {
        std::cout << "Ошибка! Введите число: ";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    return value;
}

void printMenu() {
    std::cout << "\n========== МЕНЮ ПРОГРАММЫ ==========\n";
    std::cout << "1. TreeFun2 (список -> идеально сбалансированное дерево)\n";
    std::cout << "2. TreeFun6 (итератор корень-право-лево)\n";
    std::cout << "3. TreeFun10 (количество узлов с множественным покрытием)\n";
    std::cout << "0. Выход\n";
    std::cout << "=====================================\n";
    std::cout << "Выберите пункт: ";
}

int main() {
    srand(time(NULL));
    
    int choice;
    do {
        printMenu();
        choice = getIntInput();
        
        switch (choice) {
            case 1:
                taskTreeFun2();
                break;
            case 2:
                taskTreeFun6();
                break;
            case 3:
                taskTreeFun10();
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