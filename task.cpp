#include "task.h"
#include <fstream>
#include <iostream>
#include <cstring>
using namespace std;

// Задача File15
void task_file15() {
    char filename[100];
    cout << "Введите имя файла: ";
    cin >> filename;
    
    ifstream f(filename, ios::binary);
    if (!f) {
        cout << "Файл не найден!" << endl;
        return;
    }
    
    double x;
    int num = 1;
    double sum = 0;
    
    while (f.read((char*)&x, sizeof(double))) {
        if (num % 2 == 0) sum += x;
        num++;
    }
    
    f.close();
    
    if (num == 1) cout << "Файл пуст!" << endl;
    else cout << "Сумма элементов с четными номерами: " << sum << endl;
}

// Задача File38
void task_file38() {
    char name[100];
    cout << "Имя файла: ";
    cin >> name;
    
    fstream f(name, ios::in | ios::out | ios::binary);
    if (!f) {
        cout << "Файл не найден\n";
        return;
    }
    
    f.seekg(0, ios::end);
    int size = f.tellg();
    int k = size / sizeof(int);
    
    if (k == 0) {
        cout << "Файл пуст\n";
        f.close();
        return;
    }
    
    int* a = new int[k];
    f.seekg(0);
    f.read((char*)a, size);
    f.close();
    
    // Вывод исходного файла
    cout << "Было: ";
    for (int i = 0; i < k; i++) cout << a[i] << " ";
    cout << "\n";
    
    int* b = new int[k*2];
    int j = 0;
    
    for (int i = 0; i < k; i++) {
        b[j++] = a[i];
        if (i % 2 == 0) b[j++] = a[i];
    }
    
    ofstream f2(name, ios::binary | ios::trunc);
    f2.write((char*)b, j * sizeof(int));
    f2.close();
    
    // Вывод результата
    cout << "Стало: ";
    for (int i = 0; i < j; i++) cout << b[i] << " ";
    cout << "\n";
    
    delete[] a;
    delete[] b;
}

// Задача File57
void task_file57() {
    char arch[100], s1[100], s2[100];
    
    cout << "Имя архива: ";
    cin >> arch;
    cout << "Файл для начальных элементов: ";
    cin >> s1;
    cout << "Файл для конечных элементов: ";
    cin >> s2;
    
    ifstream f(arch, ios::binary);
    if (!f) {
        cout << "Архив не найден\n";
        return;
    }
    
    int first[100], last[100], cnt = 0;
    
    while (true) {
        int sz;
        f.read((char*)&sz, 4);
        if (!f) break;
        
        if (sz > 0) {
            int x;
            f.read((char*)&x, 4);
            first[cnt] = x;
            
            if (sz == 1) {
                last[cnt] = x;
            } else {
                f.seekg((sz-2)*4, ios::cur);
                int y;
                f.read((char*)&y, 4);
                last[cnt] = y;
            }
        } else {
            first[cnt] = 0;
            last[cnt] = 0;
        }
        cnt++;
    }
    
    f.close();
    
    // ВЫВОД В КОНСОЛЬ
    cout << "\nНачальные элементы (" << cnt << " шт.): ";
    for (int i = 0; i < cnt; i++) {
        cout << first[i] << " ";
    }
    
    cout << "\nКонечные элементы (" << cnt << " шт.):  ";
    for (int i = 0; i < cnt; i++) {
        cout << last[i] << " ";
    }
    cout << "\n";
    
    ofstream f1(s1, ios::binary);
    f1.write((char*)first, cnt*4);
    f1.close();
    
    ofstream f2(s2, ios::binary);
    f2.write((char*)last, cnt*4);
    f2.close();
    
    cout << "Файлы " << s1 << " и " << s2 << " созданы\n";
}

int findClosingBracket(const char* s, int pos, int level);
int findComma(const char* s, int pos, int end, int level);
bool parseParams(const char* s, int start, int end, bool isAnd);
bool eval(const char* s, int& pos);

// Рекурсивный поиск закрывающей скобки 
int findClosingBracket(const char* s, int pos, int level) {
    if (s[pos] == '\0') return -1;
    
    int newLevel = level;
    if (s[pos] == '(') newLevel++;
    if (s[pos] == ')') newLevel--;
    
    if (newLevel == 0) return pos;
    
    return findClosingBracket(s, pos + 1, newLevel);
}

// Рекурсивный поиск запятой на верхнем уровне
int findComma(const char* s, int pos, int end, int level) {
    if (pos > end) return -1;
    
    int newLevel = level;
    if (s[pos] == '(') newLevel++;
    if (s[pos] == ')') newLevel--;
    
    if (s[pos] == ',' && newLevel == 0) return pos;
    
    return findComma(s, pos + 1, end, newLevel);
}

// Разбор параметров рекурсивно 
bool parseParams(const char* s, int start, int end, bool isAnd) {
    if (start > end) {
        return isAnd ? true : false;  // нет параметров
    }
    
    int commaPos = findComma(s, start, end, 0);
    
    if (commaPos == -1) {
        // Один параметр
        int pos = start;
        return eval(s, pos);
    } else {
        // Несколько параметров
        int pos = start;
        bool firstVal = eval(s, pos);
        
        if (isAnd) {
            return firstVal && parseParams(s, commaPos + 1, end, isAnd);
        } else {
            return firstVal || parseParams(s, commaPos + 1, end, isAnd);
        }
    }
}

// Рекурсивное вычисление
bool eval(const char* s, int& pos) {
    // Базовые случаи
    if (s[pos] == 'T') {
        pos++;
        return true;
    }
    if (s[pos] == 'F') {
        pos++;
        return false;
    }
    
    // AND
    if (s[pos] == 'A' && s[pos+1] == 'n' && s[pos+2] == 'd') {
        pos += 4; // пропускаем "And("
        int closingPos = findClosingBracket(s, pos, 1);
        
        bool result = parseParams(s, pos, closingPos - 1, true);
        
        pos = closingPos + 1; // пропускаем ')'
        return result;
    }
    
    // OR
    if (s[pos] == 'O' && s[pos+1] == 'r') {
        pos += 3; // пропускаем "Or("
        int closingPos = findClosingBracket(s, pos, 1);
        
        bool result = parseParams(s, pos, closingPos - 1, false);
        
        pos = closingPos + 1; // пропускаем ')'
        return result;
    }
    
    // NOT
    if (s[pos] == 'N' && s[pos+1] == 'o' && s[pos+2] == 't') {
        pos += 4; // пропускаем "Not("
        bool val = eval(s, pos);
        pos++; // пропускаем ')'
        return !val;
    }
    
    return false;
}

// Задача Recur24 
void task_recur24() {
    char s[200];
    cout << "Введите выражение без пробелов (T,F,And(...),Or(...),Not(...)): ";
    cin >> ws;
    cin.getline(s, 200);
    
    int pos = 0;
    bool result = eval(s, pos);
    
    cout << "Результат: " << (result ? "True" : "False") << endl;
}