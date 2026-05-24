#include "task.h"

// ========== ВСПОМОГАТЕЛЬНЫЕ ФУНКЦИИ ==========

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

void printList(const std::list<int>& l) {
    for (std::list<int>::const_iterator it = l.begin(); it != l.end(); ++it) {
        std::cout << *it << " ";
    }
    std::cout << std::endl;
}

void printStringDeque(const std::deque<std::string>& d) {
    for (std::deque<std::string>::const_iterator it = d.begin(); it != d.end(); ++it) {
        std::cout << *it << " ";
    }
    std::cout << std::endl;
}

// ========== ЗАДАЧА STL3Alg6 ==========

void taskSTL3Alg6() {
    std::cout << "\n=== Задача STL3Alg6 ===\n";
    std::cout << "Продублировать последний элемент списка, совпадающий с элементом из первой половины вектора\n";
    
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
            std::cout << "Введите имя файла для вектора: ";
            std::cin >> filename;
            V = readNumbersFromFile(filename);
            break;
        }
        default:
            std::cout << "Неверный выбор!\n";
            return;
    }
    
    if (V.size() % 2 != 0) {
        std::cout << "Ошибка: вектор должен иметь четное количество элементов!\n";
        return;
    }
    
    // Заполняем список
    std::list<int> L;
    std::cout << "\n--- Заполнение списка ---\n";
    fillMethodMenu();
    std::cin >> choice;
    
    switch (choice) {
        case 1: {
            std::vector<int> temp = readNumbersFromKeyboard();
            L.assign(temp.begin(), temp.end());
            break;
        }
        case 2: {
            std::vector<int> temp = readNumbersRandom();
            L.assign(temp.begin(), temp.end());
            break;
        }
        case 3: {
            std::string filename;
            std::cout << "Введите имя файла для списка: ";
            std::cin >> filename;
            std::vector<int> temp = readNumbersFromFile(filename);
            L.assign(temp.begin(), temp.end());
            break;
        }
        default:
            std::cout << "Неверный выбор!\n";
            return;
    }
    
    std::cout << "Вектор V: ";
    printVector(V);
    std::cout << "Список L: ";
    printList(L);
    
    // Первая половина вектора
    std::vector<int> firstHalf(V.begin(), V.begin() + V.size() / 2);
    
    // Ищем последний элемент списка, который есть в первой половине вектора
    std::list<int>::iterator found = L.end();
    
    for (std::list<int>::iterator it = L.begin(); it != L.end(); ++it) {
        std::vector<int>::iterator vecIt = std::find(firstHalf.begin(), firstHalf.end(), *it);
        if (vecIt != firstHalf.end()) {
            found = it;
        }
    }
    
    if (found != L.end()) {
        int value = *found;
        std::list<int>::iterator nextIt = found;
        ++nextIt;
        L.insert(nextIt, value);
        std::cout << "Найден элемент " << value << ", дублируем его\n";
    } else {
        std::cout << "В списке нет элементов, совпадающих с элементами первой половины вектора\n";
    }
    
    std::cout << "Список после преобразования: ";
    printList(L);
}

// ========== ЗАДАЧА STL3Alg25 ==========

void taskSTL3Alg25() {
    std::cout << "\n=== Задача STL3Alg25 ===\n";
    std::cout << "В первой половине заменить отрицательные на -1, во второй половине положительные на 1\n";
    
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
    
    if (V.size() % 2 != 0) {
        std::cout << "Ошибка: вектор должен иметь четное количество элементов!\n";
        return;
    }
    
    std::cout << "Исходный вектор: ";
    printVector(V);
    
    // Первая половина: заменяем отрицательные на -1
    std::vector<int>::iterator mid = V.begin() + V.size() / 2;
    std::replace_if(V.begin(), mid, [](int x) { return x < 0; }, -1);
    
    // Вторая половина: заменяем положительные на 1
    std::replace_if(mid, V.end(), [](int x) { return x > 0; }, 1);
    
    std::cout << "Вектор после преобразования: ";
    printVector(V);
}

// ========== ЗАДАЧА STL3Alg41 ==========

void taskSTL3Alg41() {
    std::cout << "\n=== Задача STL3Alg41 ===\n";
    std::cout << "Перегруппировка списка: сначала положительные, затем неположительные\n";
    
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
    
    std::list<int> L(numbers.begin(), numbers.end());
    
    std::cout << "Исходный список: ";
    printList(L);
    
    // Перегруппируем: сначала положительные, затем неположительные (0 и отрицательные)
    std::stable_partition(L.begin(), L.end(), [](int x) { return x > 0; });
    
    std::cout << "Список после перегруппировки: ";
    printList(L);
}




std::string makePairString(const std::string& left, const std::string& right) {
    std::string result;
    if (!left.empty() && !right.empty()) {
        result += left[0];                      // первая буква левого слова
        result += right[right.length() - 1];    // последняя буква правого слова
    }
    return result;
}

// ========== ЗАДАЧА STL3Alg61 ==========
void taskSTL3Alg61() {
    std::cout << "\n=== Задача STL3Alg61 ===\n";
    std::cout << "Построение строк из пар соседних слов: первая буква левого + последняя буква правого\n";
    
    std::list<std::string> L;
    int n;
    int choice;
    
    std::cout << "\n--- Способ заполнения ---\n";
    std::cout << "1. С клавиатуры\n";
    std::cout << "2. Случайными словами\n";
    std::cout << "3. Из файла\n";
    std::cout << "Выберите способ: ";
    std::cin >> choice;
    
    switch (choice) {
        case 1: {
            std::cout << "Введите количество слов: ";
            std::cin >> n;
            std::cout << "Введите " << n << " английских слов: ";
            for (int i = 0; i < n; i++) {
                std::string word;
                std::cin >> word;
                L.push_back(word);
            }
            break;
        }
        case 2: {
            std::cout << "Введите количество слов: ";
            std::cin >> n;
            for (int i = 0; i < n; i++) {
                int len = rand() % 8 + 3;
                std::string word;
                for (int j = 0; j < len; j++) {
                    word += 'a' + rand() % 26;
                }
                L.push_back(word);
            }
            std::cout << "Сгенерированные слова: ";
            for (std::list<std::string>::const_iterator it = L.begin(); it != L.end(); ++it) {
                std::cout << *it << " ";
            }
            std::cout << std::endl;
            break;
        }
        case 3: {
            std::string filename;
            std::cout << "Введите имя файла: ";
            std::cin >> filename;
            std::ifstream file(filename.c_str());
            if (!file.is_open()) {
                std::cout << "Не удалось открыть файл!" << std::endl;
                return;
            }
            std::string word;
            while (file >> word) {
                L.push_back(word);
            }
            file.close();
            break;
        }
        default:
            std::cout << "Неверный выбор!\n";
            return;
    }
    
    if (L.size() < 2) {
        std::cout << "Ошибка: нужно хотя бы 2 слова для создания пар!" << std::endl;
        return;
    }
    
    std::cout << "Исходный список слов: ";
    for (std::list<std::string>::const_iterator it = L.begin(); it != L.end(); ++it) {
        std::cout << *it << " ";
    }
    std::cout << std::endl;
    
    // Создаем дек для результата
    std::deque<std::string> D;
    

    std::adjacent_difference(L.begin(), L.end(),
                              std::back_inserter(D),
                              makePairString);
    

    if (!D.empty()) {
        D.pop_front();
    }
    
    std::cout << "Полученный дек: ";
    for (std::deque<std::string>::const_iterator it = D.begin(); it != D.end(); ++it) {
        std::cout << *it << " ";
    }
    std::cout << std::endl;
}