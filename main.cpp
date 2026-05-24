#include <iostream>
#include "task.h"
#include <string>
#include <fstream>
#include <vector>
#include <limits>
#include <iomanip>
#include <algorithm>
#ifdef _WIN64
#include <windows.h>
#endif

int main() {
    using namespace std;
    #ifdef _WIN64
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);
    #endif
    int choice;
    do {
        cout << "\n=== ВЫПОЛНЕНИЕ ЗАДАНИЙ 10 ВАРИАНТА ===" << endl;
        cout << "1. Dynamic12 (Стек - извлечение 5 элементов)" << endl;
        cout << "2. Dynamic15 (Очередь - разделение по четным/нечетным номерам)" << endl;
        cout << "3. ListWork10 (Список - поиск первого кратного 4)" << endl;
        cout << "4. ListWork23 (Список - вставка после каждого 3-го элемента)" << endl;
        cout << "5. ListWork60 (Список - вставка в упорядоченный список)" << endl;
        cout << "0. Выход" << endl;
        cout << "Выберите: ";
        while (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Неверный ввод! Введите число: ";
        }
        switch (choice) {
        case 1: {
            cout << "\n=== Задание Dynamic12 ===" << endl;
            LinkedListStack stack12;
            int choice12;
            do {
                cout << "\n=== Выберите Способ заполнения стека ===" << endl;
                cout << "1. С клавиатуры" << endl;
                cout << "2. Рандомно" << endl;
                cout << "3. С файла" << endl;
                cout << "4. Действия со стеком" << endl;
                cout << "5. Решение задания Dynamic12" << endl;
                cout << "0. Назад" << endl;
                cout << "Выберите: ";
                while (!(cin >> choice12)) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Неверный ввод! Введите число: ";
                }
                switch (choice12) {
                case 1:
                    inputfromkeyboardstack(stack12);
                    break;
                case 2:
                    inputfromRandomStack(stack12);
                    break;
                case 3: {
                    char filename[100];
                    cout << "Введите имя файла из которого хотите считать данные: ";
                    cin >> filename;
                    inputfromFileStack(stack12, filename);
                    break;
                }
                case 4:
                    AddDelShowStack(stack12);
                    break;
                case 5:
                    Dynamic12(stack12);
                    break;
                case 0:
                    cout << "Возврат\n";
                    break;
                default:
                    cout << "Неверный ввод\n";
                    break;
                }
            } while (choice12 != 0);
            break;
        }
        case 2: {
            Dynamic15();
            break;
        }
        case 3: {
            cout << "\n=== Задание ListWork10 ===" << endl;
            LinkedList list10;
            int choice10;
            do {
                cout << "\n=== Выберите Способ заполнения списка ===" << endl;
                cout << "1. С клавиатуры" << endl;
                cout << "2. Рандомно" << endl;
                cout << "3. С файла" << endl;
                cout << "4. Действия со списком" << endl;
                cout << "5. Решение задания ListWork10" << endl;
                cout << "0. Назад" << endl;
                cout << "Выберите: ";
                while (!(cin >> choice10)) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Неверный ввод! Введите число: ";
                }
                switch (choice10) {
                case 1:
                    inputfromkeyboard(list10);
                    break;
                case 2:
                    inputfromRandom(list10);
                    break;
                case 3: {
                    char filename[100];
                    cout << "Введите имя файла из которого хотите считать данные: ";
                    cin >> filename;
                    inputfromFile(list10, filename);
                    break;
                }
                case 4:
                    AddDelFind(list10);
                    break;
                case 5:
                    Listwork10(list10);
                    break;
                case 0:
                    cout << "Возврат\n";
                    break;
                default:
                    cout << "Неверный ввод\n";
                    break;
                }
            } while (choice10 != 0);
            break;
        }
        case 4: {
            cout << "\n=== Задание ListWork23 ===" << endl;
            LinkedList list23;
            int choice23;
            do {
                cout << "\n=== Выберите Способ заполнения списка ===" << endl;
                cout << "1. С клавиатуры" << endl;
                cout << "2. Рандомно" << endl;
                cout << "3. С файла" << endl;
                cout << "4. Действия со списком" << endl;
                cout << "5. Решение задания ListWork23" << endl;
                cout << "0. Назад" << endl;
                cout << "Выберите: ";
                while (!(cin >> choice23)) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Неверный ввод! Введите число: ";
                }
                switch (choice23) {
                case 1:
                    inputfromkeyboard(list23);
                    break;
                case 2:
                    inputfromRandom(list23);
                    break;
                case 3: {
                    char filename[100];
                    cout << "Введите имя файла из которого хотите считать данные: ";
                    cin >> filename;
                    inputfromFile(list23, filename);
                    break;
                }
                case 4:
                    AddDelFind(list23);
                    break;
                case 5: {
                    int m;
                    cout << "Введите значение которое хотите вставить после каждого третьего элемента списка: ";
                    cin >> m;
                    Listwork23(list23, m);
                    break;
                }
                case 0:
                    cout << "Возврат\n";
                    break;
                default:
                    cout << "Неверный ввод\n";
                    break;
                }
            } while (choice23 != 0);
            break;
        }
        case 5: {
            cout << "\n=== Задание ListWork60 ===" << endl;
            LinkedList list60;
            int choice60;
            do {
                cout << "\n=== Выберите Способ заполнения списка ===" << endl;
                cout << "1. С клавиатуры" << endl;
                cout << "2. Рандомно" << endl;
                cout << "3. С файла" << endl;
                cout << "4. Действия со списком" << endl;
                cout << "5. Решение задания ListWork60" << endl;
                cout << "0. Назад" << endl;
                cout << "Выберите: ";
                while (!(cin >> choice60)) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Неверный ввод! Введите число: ";
                }
                switch (choice60) {
                case 1:
                    inputfromkeyboard(list60);
                    break;
                case 2:
                    inputfromRandom(list60);
                    break;
                case 3: {
                    char filename[100];
                    cout << "Введите имя файла из которого хотите считать данные: ";
                    cin >> filename;
                    inputfromFile(list60, filename);
                    break;
                }
                case 4:
                    AddDelFind(list60);
                    break;
                case 5: {
                    int m;
                    cout << "Введите значение которое хотите вставить в список: ";
                    cin >> m;
                    Listwork60(list60, m);
                    break;
                }
                case 0:
                    cout << "Возврат\n";
                    break;
                default:
                    cout << "Неверный ввод\n";
                    break;
                }
            } while (choice60 != 0);
            break;
        }
        case 0:
            cout << "Выход из программы...\n";
            break;
        default: {
            cout << "Неверный выбор\n";
            break;
        }
    } 
    }
    while (choice != 0);
    return 0;
}