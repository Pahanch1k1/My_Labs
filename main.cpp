#include "task.h"
#include <cstdlib>
#include <ctime>

void printMenu() {
    std::cout << "\n========== МЕНЮ ==========\n";
    std::cout << "1. Код Хемминга\n";
    std::cout << "2. Код Хаффмана\n";
    std::cout << "3. Азбука Морзе\n";
    std::cout << "0. Выход\n";
    std::cout << "==========================\n";
    std::cout << "Выберите: ";
}

int getInt() {
    int v;
    while (!(std::cin >> v)) {
        std::cout << "Ошибка! Введите число: ";
        std::cin.clear();
        std::cin.ignore(10000, '\n');
    }
    return v;
}

int main() {
    srand(time(NULL));
    int choice;
    do {
        printMenu();
        choice = getInt();
        switch (choice) {
            case 1: taskHamming(); break;
            case 2: taskHuffman(); break;
            case 3: taskMorse(); break;
            case 0: std::cout << "До свидания!\n"; break;
            default: std::cout << "Неверный выбор (0-3)\n";
        }
    } while (choice != 0);
    return 0;
}