#include "task.h"
#include <cstdlib>
#include <ctime>

void printMenu() {
    std::cout << "\n========== МЕНЮ ПРОГРАММЫ ==========\n";
    std::cout << "1. Задача STL2Seq3 (вывод половин вектора)\n";
    std::cout << "2. Задача STL2Seq9 (добавление в начало дека)\n";
    std::cout << "3. Задача STL2Seq28 (удаление из дека)\n";
    std::cout << "4. Задача STL1Iter8 (фильтрация чисел по длине)\n";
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
                taskSTL2Seq3();
                break;
            case 2:
                taskSTL2Seq9();
                break;
            case 3:
                taskSTL2Seq28();
                break;
            case 4:
                taskSTL1Iter8();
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