#include "task.h"
#include <iostream>
#include <fstream>
#include <cstring>
using namespace std;


int main() {
    
    while (true) {
        cout << "\n===== МЕНЮ =====" << endl;
        cout << "1 - File15 (сумма четных номеров)" << endl;
        cout << "2 - File38 (дублировать нечетные)" << endl;
        cout << "3 - File57 (начальные/конечные из архива)" << endl;
        cout << "4 - Recur24 (логическое выражение)" << endl;
        cout << "0 - Выход" << endl;
        cout << "================" << endl;
        cout << "Выберите задачу: ";
        
        int choice;
        cin >> choice;
        
        switch(choice) {
            case 1: task_file15(); break;
            case 2: task_file38(); break;
            case 3: task_file57(); break;
            case 4: task_recur24(); break;
            case 0: cout << "Stop" << endl; return 0;
            default: cout << "Неверный выбор!" << endl;
        }
    }
    
    return 0;
}