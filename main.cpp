#include "task.h"
#include <cstdlib>
#include <ctime>

void printMenu() {
    std::cout << "\n========== МЕНЮ ПРОГРАММЫ ==========\n";
    std::cout << "1. Задача ListWork41 (вывод между min и max)\n";
    std::cout << "2. Задача ListWork63 (вывод в файл в обратном порядке)\n";
    std::cout << "3. Задача ListWork67 (кольцо с шагом 2)\n";
    std::cout << "4. Задача ListWork46 (создание барьерного элемента)\n";
    std::cout << "5. Задача 6 (числа между min и max в обратном порядке)\n";
    std::cout << "0. Выход\n";
    std::cout << "=====================================\n";
    std::cout << "Выберите пункт: ";
}

void fillMethodMenu() {
    std::cout << "\n--- Способ заполнения ---\n";
    std::cout << "1. С клавиатуры\n";
    std::cout << "2. Случайными числами\n";
    std::cout << "3. Из файла\n";
    std::cout << "Выберите способ: ";
}

void taskListWork41() {
    std::cout << "\n=== Задача ListWork41 ===\n";
    std::cout << "Вывод элементов между наименьшим и наибольшим элементами\n\n";
    
    DoublyLinkedList list;
    int choice;
    fillMethodMenu();
    std::cin >> choice;
    
    switch (choice) {
        case 1:
            list.fillFromKeyboard();
            break;
        case 2: {
            int count;
            std::cout << "Введите количество элементов: ";
            std::cin >> count;
            list.fillRandom(count);
            break;
        }
        case 3: {
            char filename[100];
            std::cout << "Введите имя файла: ";
            std::cin >> filename;
            list.fillFromFile(filename);
            break;
        }
        default:
            std::cout << "Неверный выбор!\n";
            return;
    }
    
    std::cout << "Исходный список: ";
    list.print();
    list.printBetweenMinMax();
}

void taskListWork63() {
    std::cout << "\n=== Задача ListWork63 ===\n";
    std::cout << "Вывод содержимого списка в файл в обратном порядке\n\n";
    
    DoublyLinkedList list;
    int choice;
    fillMethodMenu();
    std::cin >> choice;
    
    switch (choice) {
        case 1:
            list.fillFromKeyboard();
            break;
        case 2: {
            int count;
            std::cout << "Введите количество элементов: ";
            std::cin >> count;
            list.fillRandom(count);
            break;
        }
        case 3: {
            char filename[100];
            std::cout << "Введите имя входного файла: ";
            std::cin >> filename;
            list.fillFromFile(filename);
            break;
        }
        default:
            std::cout << "Неверный выбор!\n";
            return;
    }
    
    std::cout << "Исходный список: ";
    list.print();
    
    char outFilename[100];
    std::cout << "Введите имя выходного файла: ";
    std::cin >> outFilename;
    
    list.writeReverseToFileAndDelete(outFilename);
    std::cout << "После выполнения список: ";
    list.print();
}

void taskListWork67() {
    std::cout << "\n=== Задача ListWork67 ===\n";
    std::cout << "Вывод содержимого кольца с шагом 2\n\n";
    
    CircularList list;
    int choice;
    fillMethodMenu();
    std::cin >> choice;
    
    switch (choice) {
        case 1:
            list.fillFromKeyboard();
            break;
        case 2: {
            int count;
            std::cout << "Введите количество элементов: ";
            std::cin >> count;
            list.fillRandom(count);
            break;
        }
        case 3: {
            char filename[100];
            std::cout << "Введите имя входного файла: ";
            std::cin >> filename;
            list.fillFromFile(filename);
            break;
        }
        default:
            std::cout << "Неверный выбор!\n";
            return;
    }
    
    std::cout << "Исходное кольцо: ";
    list.print();
    
    char outFilename[100];
    std::cout << "Введите имя выходного файла: ";
    std::cin >> outFilename;
    
    list.writeWithStep2AndDelete(outFilename);
    std::cout << "После выполнения кольцо: ";
    list.print();
}

void taskListWork46() {
    std::cout << "\n=== Задача ListWork46 ===\n";
    std::cout << "Преобразование списка в циклический с барьерным элементом\n\n";
    
    DoublyLinkedList list;
    int choice;
    fillMethodMenu();
    std::cin >> choice;
    
    switch (choice) {
        case 1:
            list.fillFromKeyboard();
            break;
        case 2: {
            int count;
            std::cout << "Введите количество элементов: ";
            std::cin >> count;
            list.fillRandom(count);
            break;
        }
        case 3: {
            char filename[100];
            std::cout << "Введите имя файла: ";
            std::cin >> filename;
            list.fillFromFile(filename);
            break;
        }
        default:
            std::cout << "Неверный выбор!\n";
            return;
    }
    
    std::cout << "Исходный список: ";
    list.print();
    
    Node* first = list.getFirst();
    Node* last = list.getLast();
    
    Node* barrier = createBarrier(first, last);
    
    std::cout << "Барьерный элемент создан со значением: " << barrier->getData() << std::endl;
    std::cout << "Барьерный элемент связан с первым и последним элементами списка\n";
    
    if (barrier->getNext() != NULL) {
        std::cout << "barrier->next указывает на элемент: ";
        if (barrier->getNext() == first) {
            std::cout << "первый элемент списка" << std::endl;
        } else if (barrier->getNext() == barrier) {
            std::cout << "сам на себя (список был пуст)" << std::endl;
        } else {
            std::cout << barrier->getNext()->getData() << std::endl;
        }
    }
    
    if (barrier->getPrev() != NULL) {
        std::cout << "barrier->prev указывает на элемент: ";
        if (barrier->getPrev() == last) {
            std::cout << "последний элемент списка" << std::endl;
        } else if (barrier->getPrev() == barrier) {
            std::cout << "сам на себя (список был пуст)" << std::endl;
        } else {
            std::cout << barrier->getPrev()->getData() << std::endl;
        }
    }
    
    delete barrier;
    std::cout << "\nБарьерный элемент удален" << std::endl;
}

void task6() {
    std::cout << "\n=== Задача 6 ===\n";
    std::cout << "Вывод чисел между наибольшим и наименьшим в обратном порядке\n\n";
    
    CircularList list;
    int choice;
    fillMethodMenu();
    std::cin >> choice;
    
    switch (choice) {
        case 1:
            list.fillFromKeyboard();
            break;
        case 2: {
            int count;
            std::cout << "Введите количество элементов (не менее 2): ";
            std::cin >> count;
            if (count < 2) {
                std::cout << "Количество элементов должно быть не менее 2!\n";
                return;
            }
            list.fillRandom(count);
            break;
        }
        case 3: {
            char filename[100];
            std::cout << "Введите имя файла: ";
            std::cin >> filename;
            list.fillFromFile(filename);
            break;
        }
        default:
            std::cout << "Неверный выбор!\n";
            return;
    }
    
    std::cout << "Исходный циклический список: ";
    list.print();
    list.printBetweenMinMaxReverse();
}

int main() {
    srand(time(NULL));
    
    int choice;
    do {
        printMenu();
        std::cin >> choice;
        
        switch (choice) {
            case 1:
                taskListWork41();
                break;
            case 2:
                taskListWork63();
                break;
            case 3:
                taskListWork67();
                break;
            case 4:
                taskListWork46();
                break;
            case 5:
                task6();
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