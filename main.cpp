#include "task.h"
#include <cstdlib>
#include <ctime>

void printMenu() {
    std::cout << "\n========== МЕНЮ ПРОГРАММЫ ==========\n";
    std::cout << "1. Задача STL3Alg6 (продублировать элемент списка)\n";
    std::cout << "2. Задача STL3Alg25 (замена в векторе)\n";
    std::cout << "3. Задача STL3Alg41 (перегруппировка списка)\n";
    std::cout << "4. Задача STL3Alg61 (парная обработка слов)\n";
    std::cout << "0. Выход\n";
    std::cout << "=====================================\n";
    std::cout << "Выберите пункт: ";
}

int main() {
    srand(time(NULL));
    
    int choice;
    do {
        printMenu();
        std::cin >> choice;
        
        switch (choice) {
            case 1:
                taskSTL3Alg6();
                break;
            case 2:
                taskSTL3Alg25();
                break;
            case 3:
                taskSTL3Alg41();
                break;
            case 4:
                taskSTL3Alg61();
                break;
            case 0:
                std::cout << "До свидания!\n";
                break;
            default:
                std::cout << "Неверный выбор! Попробуйте снова.\n";
        }
    } while (choice != 0);
    
    return 0;
}