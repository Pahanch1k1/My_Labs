#include "task.h"
#include <cstdlib>
#include <ctime>

void printMenu() {
    std::cout << "\n========== МЕНЮ ПРОГРАММЫ ==========\n";
    std::cout << "1. Задача STL5Assoc3 (поиск векторов, содержащих V0)\n";
    std::cout << "2. Задача STL5Assoc15 (подсчет повторений чисел)\n";
    std::cout << "3. Задача STL5Assoc22 (группировка слов по последней букве)\n";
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
                taskSTL5Assoc3();
                break;
            case 2:
                taskSTL5Assoc15();
                break;
            case 3:
                taskSTL5Assoc22();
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