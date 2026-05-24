#include "task.h"

// ========== ВСПОМОГАТЕЛЬНЫЕ ФУНКЦИИ ДЛЯ ЧИСЕЛ ==========

void fillMethodMenu() {
    std::cout << "\n--- Способ заполнения ---\n";
    std::cout << "1. С клавиатуры\n";
    std::cout << "2. Случайными числами\n";
    std::cout << "3. Из файла\n";
    std::cout << "Выберите способ: ";
}

std::vector<int> readNumbersFromKeyboard() {
    std::vector<int> numbers;
    int n;
    std::cout << "Введите количество элементов: ";
    std::cin >> n;
    std::cout << "Введите " << n << " целых чисел: ";
    for (int i = 0; i < n; i++) {
        int value;
        std::cin >> value;
        numbers.push_back(value);
    }
    return numbers;
}

std::vector<int> readNumbersRandom() {
    std::vector<int> numbers;
    int n;
    std::cout << "Введите количество элементов: ";
    std::cin >> n;
    for (int i = 0; i < n; i++) {
        numbers.push_back(rand() % 201 - 100);
    }
    std::cout << "Сгенерированные числа: ";
    for (int i = 0; i < n; i++) {
        std::cout << numbers[i] << " ";
    }
    std::cout << std::endl;
    return numbers;
}

std::vector<int> readNumbersFromFile(const std::string& filename) {
    std::vector<int> numbers;
    std::ifstream file(filename.c_str());
    if (!file.is_open()) {
        std::cout << "Не удалось открыть файл!" << std::endl;
        return numbers;
    }
    int value;
    while (file >> value) {
        numbers.push_back(value);
    }
    file.close();
    return numbers;
}

void printVector(const std::vector<int>& v) {
    for (std::vector<int>::const_iterator it = v.begin(); it != v.end(); ++it) {
        std::cout << *it << " ";
    }
    std::cout << std::endl;
}

void printDeque(const std::deque<int>& d) {
    for (std::deque<int>::const_iterator it = d.begin(); it != d.end(); ++it) {
        std::cout << *it << " ";
    }
    std::cout << std::endl;
}

// ========== ФУНКЦИИ ДЛЯ STL1Iter8 (СТРОКИ-ЧИСЛА) ==========

// Генерация случайного числа разной длины (как строка)
std::string generateRandomNumberString() {
    // Случайная длина от 1 до 20
    int length = rand() % 20 + 1;
    
    // Делаем так, чтобы чаще встречались числа разной длины
    int r = rand() % 100;
    if (r < 20) {
        length = rand() % 3 + 1;      // 1-3 цифры (20%)
    } else if (r < 50) {
        length = rand() % 4 + 4;      // 4-7 цифр (30%)
    } else if (r < 75) {
        length = rand() % 4 + 8;      // 8-11 цифр (25%)
    } else {
        length = rand() % 10 + 12;    // 12-21 цифр (25%)
    }
    
    std::string number;
    for (int i = 0; i < length; i++) {
        char digit = '0' + rand() % 10;
        if (i == 0 && digit == '0' && length > 1) {
            digit = '1' + rand() % 9;
        }
        number += digit;
    }
    return number;
}

void fillStringsMethodMenu() {
    std::cout << "\n--- Способ заполнения ---\n";
    std::cout << "1. С клавиатуры\n";
    std::cout << "2. Случайными числами\n";
    std::cout << "3. Из файла\n";
    std::cout << "Выберите способ: ";
}

std::vector<std::string> readStringsFromKeyboard() {
    std::vector<std::string> strings;
    int n;
    std::cout << "Введите количество символов: ";
    std::cin >> n;
    std::cout << "Введите " << n << " символы (как строки): ";
    for (int i = 0; i < n; i++) {
        std::string value;
        std::cin >> value;
        strings.push_back(value);
    }
    return strings;
}

std::vector<std::string> readStringsRandom() {
    std::vector<std::string> strings;
    int n;
    std::cout << "Введите количество чисел: ";
    std::cin >> n;
    
    for (int i = 0; i < n; i++) {
        strings.push_back(generateRandomNumberString());
    }
    
    std::cout << "Сгенерированные числа: ";
    for (int i = 0; i < n; i++) {
        std::cout << strings[i] << " ";
    }
    std::cout << std::endl;
    return strings;
}

std::vector<std::string> readStringsFromFile(const std::string& filename) {
    std::vector<std::string> strings;
    std::ifstream file(filename.c_str());
    if (!file.is_open()) {
        std::cout << "Не удалось открыть файл!" << std::endl;
        return strings;
    }
    std::string value;
    while (file >> value) {
        strings.push_back(value);
    }
    file.close();
    return strings;
}

// ========== ЗАДАЧА STL2Seq3 ==========
void taskSTL2Seq3() {
    std::cout << "\n=== Задача STL2Seq3 ===\n";
    std::cout << "Вывод второй половины вектора, затем первой половины\n";
    
    std::vector<int> numbers;
    int choice;
    fillMethodMenu();
    std::cin >> choice;
    
    switch (choice) {
        case 1:
            numbers = readNumbersFromKeyboard();
            break;
        case 2:
            numbers = readNumbersRandom();
            break;
        case 3: {
            std::string filename;
            std::cout << "Введите имя файла: ";
            std::cin >> filename;
            numbers = readNumbersFromFile(filename);
            break;
        }
        default:
            std::cout << "Неверный выбор!\n";
            return;
    }
    
    if (numbers.size() % 2 != 0) {
        std::cout << "Ошибка: количество элементов должно быть четным!\n";
        return;
    }
    
    // Заполняем вектор через итераторы (используем конструктор)
    std::vector<int> V(numbers.begin(), numbers.end());
    
    std::cout << "Исходный вектор: ";
    printVector(V);
    
    // Выводим вторую половину
    std::cout << "Вторая половина: ";
    std::vector<int>::iterator mid = V.begin() + V.size() / 2;
    for (std::vector<int>::iterator it = mid; it != V.end(); ++it) {
        std::cout << *it << " ";
    }
    
    // Выводим первую половину
    std::cout << "\nПервая половина: ";
    for (std::vector<int>::iterator it = V.begin(); it != mid; ++it) {
        std::cout << *it << " ";
    }
    std::cout << std::endl;
}

// ========== ЗАДАЧА STL2Seq9 ==========
void taskSTL2Seq9() {
    std::cout << "\n=== Задача STL2Seq9 ===\n";
    std::cout << "Добавление в начало дека пяти средних элементов\n";
    
    std::vector<int> numbers;
    int choice;
    fillMethodMenu();
    std::cin >> choice;
    
    switch (choice) {
        case 1:
            numbers = readNumbersFromKeyboard();
            break;
        case 2:
            numbers = readNumbersRandom();
            break;
        case 3: {
            std::string filename;
            std::cout << "Введите имя файла: ";
            std::cin >> filename;
            numbers = readNumbersFromFile(filename);
            break;
        }
        default:
            std::cout << "Неверный выбор!\n";
            return;
    }
    
    if (numbers.size() < 5 || numbers.size() % 2 == 0) {
        std::cout << "Ошибка: количество элементов должно быть нечетным и >= 5!\n";
        return;
    }
    
    // Заполняем дек через итераторы
    std::deque<int> D(numbers.begin(), numbers.end());
    
    std::cout << "Исходный дек: ";
    printDeque(D);
    
    // Находим средние элементы (5 штук)
    int midIndex = D.size() / 2;
    std::deque<int> middleElements;
    for (int i = midIndex - 2; i <= midIndex + 2; i++) {
        middleElements.push_back(D[i]);
    }
    
    // Добавляем в начало дека одним вызовом insert
    D.insert(D.begin(), middleElements.begin(), middleElements.end());
    
    std::cout << "Дек после добавления: ";
    printDeque(D);
}

// ========== ЗАДАЧА STL2Seq28 ==========
void taskSTL2Seq28() {
    std::cout << "\n=== Задача STL2Seq28 ===\n";
    std::cout << "Удаление в первой половине дека элементов с четными номерами\n";
    
    std::vector<int> numbers;
    int choice;
    fillMethodMenu();
    std::cin >> choice;
    
    switch (choice) {
        case 1:
            numbers = readNumbersFromKeyboard();
            break;
        case 2:
            numbers = readNumbersRandom();
            break;
        case 3: {
            std::string filename;
            std::cout << "Введите имя файла: ";
            std::cin >> filename;
            numbers = readNumbersFromFile(filename);
            break;
        }
        default:
            std::cout << "Неверный выбор!\n";
            return;
    }
    
    if (numbers.size() % 4 != 0) {
        std::cout << "Ошибка: количество элементов должно быть кратно 4!\n";
        return;
    }
    
    // Заполняем дек через итераторы
    std::deque<int> D(numbers.begin(), numbers.end());
    
    std::cout << "Исходный дек: ";
    printDeque(D);
    
    // Создаем новый дек для результата
    std::deque<int> result;
    int halfSize = D.size() / 2;
    
    // Копируем элементы первой половины с нечетными номерами
    for (int i = 0; i < halfSize; i++) {
        if ((i + 1) % 2 != 0) {
            result.push_back(D[i]);
        }
    }
    
    // Копируем вторую половину полностью
    for (int i = halfSize; i < D.size(); i++) {
        result.push_back(D[i]);
    }
    
    D = result;
    
    std::cout << "Дек после удаления: ";
    printDeque(D);
}

// ========== ЗАДАЧА STL1Iter8 ==========
void taskSTL1Iter8() {
    std::cout << "\n=== Задача STL1Iter8 ===\n";
    std::cout << "Запись в файл чисел, длина которых не превосходит K\n";
    
    int K;
    std::string outputFilename;
    
    std::cout << "Введите K (> 0): ";
    std::cin >> K;
    std::cout << "Введите имя выходного файла: ";
    std::cin >> outputFilename;
    
    std::vector<std::string> strings;
    int choice;
    fillStringsMethodMenu();
    std::cin >> choice;
    
    switch (choice) {
        case 1:
            strings = readStringsFromKeyboard();
            break;
        case 2:
            strings = readStringsRandom();
            break;
        case 3: {
            std::string inputFilename;
            std::cout << "Введите имя входного файла: ";
            std::cin >> inputFilename;
            strings = readStringsFromFile(inputFilename);
            break;
        }
        default:
            std::cout << "Неверный выбор!\n";
            return;
    }
    
    if (strings.empty()) {
        std::cout << "Нет данных для обработки!\n";
        return;
    }
    
    std::cout << "Исходные числа: ";
    for (std::vector<std::string>::const_iterator it = strings.begin(); it != strings.end(); ++it) {
        std::cout << *it << " ";
    }
    std::cout << std::endl;
    
    // Используем remove_copy_if с лямбда-функцией
    std::vector<std::string> result;
    std::remove_copy_if(strings.begin(), strings.end(), 
                        std::back_inserter(result),
                        [K](const std::string& s) { return s.length() > K; });
    
    // Записываем результат в выходной файл
    std::ofstream outputFile(outputFilename.c_str());
    if (!outputFile.is_open()) {
        std::cout << "Не удалось создать выходной файл!" << std::endl;
        return;
    }
    
    for (std::vector<std::string>::const_iterator it = result.begin(); it != result.end(); ++it) {
        outputFile << *it << std::endl;
    }
    outputFile.close();
    
    std::cout << "Обработка завершена. Результат записан в файл '" << outputFilename << "'" << std::endl;
    std::cout << "Найдено чисел (длина <= " << K << "): " << result.size() << std::endl;
    
    if (!result.empty()) {
        std::cout << "Отфильтрованные числа: ";
        for (std::vector<std::string>::const_iterator it = result.begin(); it != result.end(); ++it) {
            std::cout << *it << " ";
        }
        std::cout << std::endl;
    }
}