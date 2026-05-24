#include <iostream>
#include <fstream>
using namespace std;

void createIntFile() {
    char name[100];
    int n, x;
    
    cout << "Имя файла: ";
    cin >> name;
    cout << "Количество чисел: ";
    cin >> n;
    
    ofstream f(name, ios::binary);
    for (int i = 0; i < n; i++) {
        cout << "Число " << i+1 << ": ";
        cin >> x;
        f.write((char*)&x, sizeof(int));
    }
    f.close();
    cout << "Файл " << name << " создан\n";
}

void createDoubleFile() {
    char name[100];
    int n;
    double x;
    
    cout << "Имя файла: ";
    cin >> name;
    cout << "Количество чисел: ";
    cin >> n;
    
    ofstream f(name, ios::binary);
    for (int i = 0; i < n; i++) {
        cout << "Число " << i+1 << ": ";
        cin >> x;
        f.write((char*)&x, sizeof(double));
    }
    f.close();
    cout << "Файл " << name << " создан\n";
}

void createArchive() {
    char name[100];
    int nFiles, size, x;
    
    cout << "Имя архива: ";
    cin >> name;
    cout << "Количество файлов в архиве: ";
    cin >> nFiles;
    
    ofstream f(name, ios::binary);
    
    for (int i = 0; i < nFiles; i++) {
        cout << "\nФайл " << i+1 << ":\n";
        cout << "Сколько элементов: ";
        cin >> size;
        
        f.write((char*)&size, sizeof(int));
        
        for (int j = 0; j < size; j++) {
            cout << "Элемент " << j+1 << ": ";
            cin >> x;
            f.write((char*)&x, sizeof(int));
        }
    }
    
    f.close();
    cout << "\nАрхив " << name << " создан\n";
}

void showHelp() {
    cout << "\n";
    cout << "Для File15 нужен файл вещественных чисел\n";
    cout << "Для File38 нужен файл целых чисел\n";
    cout << "Для File57 нужен архив в формате:\n";
    cout << "  [размер1][элементы1][размер2][элементы2]...\n";
    cout << "Для Recur24 файлы не нужны\n\n";
}

int main() {
    while (true) {
        cout << "\n=== СОЗДАНИЕ ТЕСТОВЫХ ФАЙЛОВ ===\n";
        cout << "1 - Создать файл целых чисел\n";
        cout << "2 - Создать файл вещественных чисел\n";
        cout << "3 - Создать архив\n";
        cout << "4 - Подсказка\n";
        cout << "0 - Выход\n";
        cout << "Выбор: ";
        
        int choice;
        cin >> choice;
        
        switch(choice) {
            case 1:
                createIntFile();
                break;
            case 2:
                createDoubleFile();
                break;
            case 3:
                createArchive();
                break;
            case 4:
                showHelp();
                break;
            case 0:
                cout << "До свидания!\n";
                return 0;
            default:
                cout << "Неверный выбор\n";
        }
    }
}