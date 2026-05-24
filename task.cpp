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

// ========== ВСПОМОГАТЕЛЬНЫЕ ФУНКЦИИ ДЛЯ СЛОВ ==========

void fillWordsMethodMenu() {
    std::cout << "\n--- Способ заполнения слов ---\n";
    std::cout << "1. С клавиатуры\n";
    std::cout << "2. Случайными словами (заглавные буквы)\n";
    std::cout << "3. Из файла\n";
    std::cout << "Выберите способ: ";
}

std::vector<std::string> readWordsFromKeyboard() {
    std::vector<std::string> words;
    int n;
    std::cout << "Введите количество слов: ";
    std::cin >> n;
    std::cout << "Введите " << n << " слов заглавными буквами: ";
    for (int i = 0; i < n; i++) {
        std::string word;
        std::cin >> word;
        words.push_back(word);
    }
    return words;
}

std::string generateRandomWord() {
    int length = rand() % 8 + 3;  // длина от 3 до 10
    std::string word;
    for (int i = 0; i < length; i++) {
        word += 'A' + rand() % 26;  // заглавные буквы
    }
    return word;
}

std::vector<std::string> readWordsRandom() {
    std::vector<std::string> words;
    int n;
    std::cout << "Введите количество слов: ";
    std::cin >> n;
    for (int i = 0; i < n; i++) {
        words.push_back(generateRandomWord());
    }
    std::cout << "Сгенерированные слова: ";
    for (int i = 0; i < n; i++) {
        std::cout << words[i] << " ";
    }
    std::cout << std::endl;
    return words;
}

std::vector<std::string> readWordsFromFile(const std::string& filename) {
    std::vector<std::string> words;
    std::ifstream file(filename.c_str());
    if (!file.is_open()) {
        std::cout << "Не удалось открыть файл!" << std::endl;
        return words;
    }
    std::string word;
    while (file >> word) {
        words.push_back(word);
    }
    file.close();
    return words;
}

void printWordsVector(const std::vector<std::string>& v) {
    for (std::vector<std::string>::const_iterator it = v.begin(); it != v.end(); ++it) {
        std::cout << *it << " ";
    }
    std::cout << std::endl;
}

// ========== ЗАДАЧА STL5Assoc3 ==========
// Дан вектор V0, целое число N (> 0) и набор векторов V1, ..., VN.
// Найти количество векторов Vi, в которых содержатся все элементы вектора V0
// (с учетом их повторений). Использовать алгоритм includes, применяя его в цикле
// к двум мультимножествам (multiset).
void taskSTL5Assoc3() {
    std::cout << "\n=== Задача STL5Assoc3 ===\n";
    std::cout << "Поиск векторов, содержащих все элементы V0 (с учетом повторений)\n";
    
    // Заполняем вектор V0
    std::vector<int> V0;
    int choice;
    fillMethodMenu();
    std::cin >> choice;
    
    switch (choice) {
        case 1:
            V0 = readNumbersFromKeyboard();
            break;
        case 2:
            V0 = readNumbersRandom();
            break;
        case 3: {
            std::string filename;
            std::cout << "Введите имя файла для V0: ";
            std::cin >> filename;
            V0 = readNumbersFromFile(filename);
            break;
        }
        default:
            std::cout << "Неверный выбор!\n";
            return;
    }
    
    std::cout << "Вектор V0: ";
    printVector(V0);
    
    // Создаем мультимножество из V0 (хранит элементы с повторениями)
    std::multiset<int> setV0(V0.begin(), V0.end());
    
    // Вводим количество векторов
    int N;
    std::cout << "\nВведите количество векторов N: ";
    std::cin >> N;
    
    // Создаем вектор векторов
    std::vector<std::vector<int> > vectors(N);
    
    // Заполняем каждый вектор
    for (int i = 0; i < N; i++) {
        std::cout << "\n--- Заполнение вектора V" << i + 1 << " ---\n";
        fillMethodMenu();
        std::cin >> choice;
        
        switch (choice) {
            case 1:
                vectors[i] = readNumbersFromKeyboard();
                break;
            case 2:
                vectors[i] = readNumbersRandom();
                break;
            case 3: {
                std::string filename;
                std::cout << "Введите имя файла для V" << i + 1 << ": ";
                std::cin >> filename;
                vectors[i] = readNumbersFromFile(filename);
                break;
            }
            default:
                std::cout << "Неверный выбор!\n";
                return;
        }
        
        std::cout << "V" << i + 1 << ": ";
        printVector(vectors[i]);
    }
    
    // Подсчитываем количество векторов, содержащих все элементы V0
    int count = 0;
    for (int i = 0; i < N; i++) {
        // Создаем мультимножество из текущего вектора
        std::multiset<int> setVi(vectors[i].begin(), vectors[i].end());
        
        // Проверяем, содержит ли setVi все элементы setV0
        if (std::includes(setVi.begin(), setVi.end(), 
                          setV0.begin(), setV0.end())) {
            count++;
        }
    }
    
    std::cout << "\nКоличество векторов, содержащих все элементы V0: " << count << std::endl;
}

// ========== ЗАДАЧА STL5Assoc15 ==========
// Дан вектор V. Определить количество повторений каждого числа в векторе V
// и вывести все различные элементы вектора V вместе с количеством их повторений
// (в порядке возрастания значений элементов).
void taskSTL5Assoc15() {
    std::cout << "\n=== Задача STL5Assoc15 ===\n";
    std::cout << "Подсчет количества повторений каждого числа\n";
    
    // Заполняем вектор
    std::vector<int> V;
    int choice;
    fillMethodMenu();
    std::cin >> choice;
    
    switch (choice) {
        case 1:
            V = readNumbersFromKeyboard();
            break;
        case 2:
            V = readNumbersRandom();
            break;
        case 3: {
            std::string filename;
            std::cout << "Введите имя файла: ";
            std::cin >> filename;
            V = readNumbersFromFile(filename);
            break;
        }
        default:
            std::cout << "Неверный выбор!\n";
            return;
    }
    
    std::cout << "Исходный вектор: ";
    printVector(V);
    
    // Используем отображение map для подсчета повторений
    // Ключ - число, значение - количество повторений
    std::map<int, int> M;
    
    // Заполняем отображение (без условных операторов)
    for (std::vector<int>::const_iterator it = V.begin(); it != V.end(); ++it) {
        M[*it]++;  // оператор [] создает ключ, если его нет, и увеличивает значение
    }
    
    // Выводим результат
    std::cout << "\nРезультат (число -> количество повторений):\n";
    for (std::map<int, int>::const_iterator it = M.begin(); it != M.end(); ++it) {
        std::cout << it->first << " -> " << it->second << std::endl;
    }
}

// ========== ЗАДАЧА STL5Assoc22 ==========
// Дан вектор V, элементами которого являются английские слова, набранные заглавными буквами.
// Выполнить группировку элементов вектора V, используя в качестве ключа группировки
// последнюю букву элемента: в одну группу должны входить все элементы вектора V,
// оканчивающиеся одной и той же буквой (сгруппированные элементы должны располагаться
// в порядке, обратном порядку их расположения в исходном векторе).
// Представить результат группировки в виде мультиотображения М (multimap<char, string>).
void taskSTL5Assoc22() {
    std::cout << "\n=== Задача STL5Assoc22 ===\n";
    std::cout << "Группировка слов по последней букве (в обратном порядке)\n";
    
    // Заполняем вектор слов
    std::vector<std::string> V;
    int choice;
    fillWordsMethodMenu();
    std::cin >> choice;
    
    switch (choice) {
        case 1:
            V = readWordsFromKeyboard();
            break;
        case 2:
            V = readWordsRandom();
            break;
        case 3: {
            std::string filename;
            std::cout << "Введите имя файла: ";
            std::cin >> filename;
            V = readWordsFromFile(filename);
            break;
        }
        default:
            std::cout << "Неверный выбор!\n";
            return;
    }
    
    if (V.empty()) {
        std::cout << "Нет слов для обработки!\n";
        return;
    }
    
    std::cout << "Исходный вектор слов: ";
    printWordsVector(V);
    
    // Создаем мультиотображение (ключ - последняя буква, значение - слово)
    std::multimap<char, std::string> M;
    
    // Заполняем отображение (обходим вектор в обратном порядке!)
    for (std::vector<std::string>::const_reverse_iterator it = V.rbegin(); it != V.rend(); ++it) {
        if (!it->empty()) {
            char lastChar = (*it)[it->length() - 1];
            M.insert(std::make_pair(lastChar, *it));
        }
    }
    
    // Выводим результат
    std::cout << "\nРезультат группировки (ключ -> слово):\n";
    for (std::multimap<char, std::string>::const_iterator it = M.begin(); it != M.end(); ++it) {
        std::cout << it->first << " -> " << it->second << std::endl;
    }
}