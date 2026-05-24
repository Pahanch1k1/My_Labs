#include <iostream>
#include "task.h"
using namespace std;

int main() {
    int choice;
    
    cout << "Выберите задачу для выполнения:" << endl;
    cout << "1. BackRec5 (Рюкзак археолога)" << endl;
    cout << "2. HomeDyn2 (Черепашка)" << endl;
    cout << "3. HomeDyn17 (K-ичные числа)" << endl;
    cout << "0. Выход" << endl;
    cout << "Ваш выбор: ";
    cin >> choice;
    
    switch (choice) {
        case 1:
            BackRec5();
            break;
        case 2:
            HomeDyn2();
            break;
        case 3:
            HomeDyn17();
            break;
        case 0:
            cout << "Выход..." << endl;
            break;
        default:
            cout << "Неверный выбор!" << endl;
            break;
    }
    
    return 0;
}