#include "task.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <vector>
#include <limits>

// ===== Функции для работы со списком =====

void inputfromkeyboard(LinkedList& list) {
    int n;
    std::cout << "Введите количество элементов: ";
    while (!(std::cin >> n)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Неверный ввод! Введите число: ";
    }
    if (n <= 0) {
        std::cout << "Количество должно быть положительным.\n";
        return;
    }
    for (int i = 0; i < n; i++) {
        int val;
        std::cout << "Введите значение элемента " << i + 1 << ": ";
        while (!(std::cin >> val)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Неверный ввод! Введите число: ";
        }
        list.pushBack(val);
    }
    std::cout << "Данные записаны в список" << std::endl;
}

void inputfromRandom(LinkedList& list) {
    srand(time(nullptr));
    int n;
    std::cout << "Сколько чисел добавить? ";
    while (!(std::cin >> n)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Неверный ввод! Введите число: ";
    }
    if (n <= 0) {
        std::cout << "Количество должно быть положительным.\n";
        return;
    }
    for (int i = 0; i < n; i++) {
        int val = rand() % 100 + 1;
        list.pushBack(val);
    }
    std::cout << "Случайные числа добавлены в список\n";
}

void inputfromFile(LinkedList& list, const char* filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cout << "Ошибка открытия файла\n";
        return;
    }
    int val;
    while (file >> val) {
        list.pushBack(val);
    }
    file.close();
    std::cout << "Данные успешно считаны из файла\n";
}

void AddDelFind(LinkedList& list) {
    int choice;
    do {
        std::cout << "\n=== Меню работы со списком ===";
        std::cout << "\n1 - Добавить элемент в конец";
        std::cout << "\n2 - Удалить элемент";
        std::cout << "\n3 - Найти элемент";
        std::cout << "\n4 - Показать список";
        std::cout << "\n0 - Выход";
        std::cout << "\nВыбор: ";
        std::cin >> choice;
        
        switch (choice) {
            case 1: {
                int val; 
                std::cout << "Введите значение: "; 
                std::cin >> val;
                list.pushBack(val);
                break;
            }
            case 2: {
                int val; 
                std::cout << "Введите значение для удаления: "; 
                std::cin >> val;
                if (list.remove(val)) 
                    std::cout << "Удалено\n";
                else 
                    std::cout << "Не найдено\n";
                break;
            }
            case 3: {
                int val; 
                std::cout << "Введите значение для поиска: "; 
                std::cin >> val;
                Node* node = list.find(val);
                if (node) 
                    std::cout << "Элемент найден (первое вхождение): " << node << " (значение: " << node->getValue() << ")\n";
                else 
                    std::cout << "Не найдено\n";
                break;
            }
            case 4: 
                std::cout << "Список: ";
                list.print(); 
                break;
            case 0: 
                break;
            default: 
                std::cout << "Неверный выбор\n";
        }
    } while (choice != 0);
}

// ===== ListWork10 =====
void Listwork10(const LinkedList& list) {
    std::cout << "\n=== Задание ListWork10 ===" << std::endl;
    
    if (list.isEmpty()) {
        std::cout << "Список пуст!" << std::endl;
        return;
    }
    
    std::cout << "Исходный список: ";
    list.print();
    
    Node* current = list.head;
    Node* found = nullptr;
    
    while (current) {
        if (current->value % 4 == 0) {
            found = current;
            break;
        }
        current = current->next;
    }
    
    if (found) {
        std::cout << "Найден первый элемент, кратный 4: " << found->value << std::endl;
        std::cout << "Указатель на этот элемент: " << found << std::endl;
    } else {
        std::cout << "В списке нет элементов, кратных 4!" << std::endl;
    }
}

// ===== ListWork23 =====
void Listwork23(const LinkedList& list, int m) {
    std::cout << "\n=== Задание ListWork23 ===" << std::endl;
    
    // Проверяем длину списка
    Node* current = list.head;
    int length = 0;
    while (current != nullptr) {
        length++;
        current = current->next;
    }
    
    if (length < 3) {
        std::cout << "Список содержит меньше 3 элементов. Вставка невозможна." << std::endl;
        return;
    }
    
    std::cout << "Исходный список: ";
    list.print();
    std::cout << "Вставляем значение " << m << " после каждого третьего элемента" << std::endl;
    
    current = list.head;
    Node* q;
    int k = 1;
    
    while (current != nullptr) {
        if (k % 3 == 0) {
            q = current->next;
            Node* newNode = new Node(m);
            newNode->next = q;
            current->next = newNode;
            current = q;
            k++; // Увеличиваем k, так как вставили новый элемент
        } else {
            current = current->next;
        }
        k++;
    }
    
    // Найти последний элемент нового списка
    Node* lastNode = list.head;
    while (lastNode != nullptr && lastNode->next != nullptr) {
        lastNode = lastNode->next;
    }
    
    std::cout << "Результирующий список: ";
    list.print();
    std::cout << "Ссылка на последний элемент: " << lastNode;
    if (lastNode) {
        std::cout << " (значение: " << lastNode->value << ")";
    }
    std::cout << std::endl;
}

// ===== ListWork60 =====
void Listwork60(const LinkedList& list, int m) {
    std::cout << "\n=== Задание ListWork60 ===" << std::endl;
    
    if (list.head == nullptr) {
        LinkedList newlist;
        newlist.pushBack(m);
        std::cout << "Исходный список пуст. Создан новый список с элементом " << m << std::endl;
        std::cout << "Новый список: ";
        newlist.print();
        std::cout << newlist.head << " адрес головы нового списка" << std::endl;
        return;
    }
    
    // Проверяем упорядоченность по возрастанию
    Node* current = list.head;
    bool isSorted = true;
    while (current->next != nullptr) {
        if (current->value > current->next->value) {
            isSorted = false;
            break;
        }
        current = current->next;
    }
    
    if (!isSorted) {
        std::cout << "Список не упорядочен по возрастанию. Задание не может быть выполнено." << std::endl;
        return;
    }
    
    std::cout << "Исходный список (упорядоченный): ";
    list.print();
    
    // Создаем копию списка
    LinkedList newlist = list;
    
    // Вставляем элемент с сохранением упорядоченности
    Node* newcurrent = newlist.head;
    Node* prev = nullptr;
    
    while (newcurrent != nullptr && newcurrent->value < m) {
        prev = newcurrent;
        newcurrent = newcurrent->next;
    }
    
    Node* newNode = new Node(m);
    
    if (prev == nullptr) {
        // Вставка в начало
        newNode->next = newlist.head;
        newlist.head = newNode;
        if (newlist.tail == nullptr)
            newlist.tail = newNode;
    } else {
        newNode->next = newcurrent;
        prev->next = newNode;
        
        if (newcurrent == nullptr)
            newlist.tail = newNode;
    }
    
    std::cout << "Значение " << m << " вставлено в список." << std::endl;
    std::cout << "Новый список: ";
    newlist.print();
    std::cout << newlist.head << " адрес головы нового списка" << std::endl;
}

// ===== Функции для работы со стеком =====

void inputfromkeyboardstack(LinkedListStack& stack) {
    int n;
    std::cout << "Введите количество элементов: ";
    while (!(std::cin >> n)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Неверный ввод! Введите число: ";
    }
    if (n <= 0) {
        std::cout << "Количество должно быть положительным.\n";
        return;
    }
    for (int i = 0; i < n; i++) {
        int val;
        std::cout << "Введите значение элемента " << i + 1 << ": ";
        while (!(std::cin >> val)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Неверный ввод! Введите число: ";
        }
        stack.push(val);
    }
    std::cout << "Данные записаны в стек" << std::endl;
}

void inputfromFileStack(LinkedListStack& stack, const char* filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cout << "Ошибка открытия файла\n";
        return;
    }
    int val;
    while (file >> val) {
        stack.push(val);
    }
    file.close();
    std::cout << "Данные успешно считаны из файла\n";
}

void inputfromRandomStack(LinkedListStack& stack) {
    srand(time(nullptr));
    int n;
    std::cout << "Сколько чисел добавить? ";
    while (!(std::cin >> n)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Неверный ввод! Введите число: ";
    }
    if (n <= 0) {
        std::cout << "Количество должно быть положительным.\n";
        return;
    }
    for (int i = 0; i < n; i++) {
        int val = rand() % 100 + 1;
        stack.push(val);
    }
    std::cout << "Случайные числа добавлены в стек\n";
}

void AddDelShowStack(LinkedListStack& stack) {
    int choice;
    do {
        std::cout << "\n=== Меню работы со стеком ===";
        std::cout << "\n1 - Добавить элемент (push)";
        std::cout << "\n2 - Удалить верхний элемент (pop)";
        std::cout << "\n3 - Показать стек";
        std::cout << "\n4 - Найти элемент";
        std::cout << "\n0 - Выход";
        std::cout << "\nВыбор: ";
        std::cin >> choice;
        
        switch (choice) {
            case 1: {
                int val; 
                std::cout << "Введите значение: "; 
                std::cin >> val;
                stack.push(val);
                break;
            }
            case 2: {
                stack.pop();
                break;
            }
            case 3: {
                std::cout << "Стек: ";
                stack.print();
                if (stack.head != nullptr)
                    std::cout << "Вершина: " << stack.head << " (значение: " << stack.head->getValue() << ")" << std::endl;
                break;
            }
            case 4: {
                int val;
                std::cout << "Введите значение для поиска: ";
                std::cin >> val;
                Node1* node = stack.find(val);
                if (node) 
                    std::cout << "Элемент найден: " << node << " (значение: " << node->getValue() << ")\n";
                else 
                    std::cout << "Не найдено\n";
                break;
            }
            case 0: 
                break;
            default: 
                std::cout << "Неверный выбор\n";
        }
    } while (choice != 0);
}

// ===== Dynamic12 =====
int Pop(TStack& S) {
    if (S.Top == nullptr) {
        std::cout << "Стек пуст! Невозможно извлечь элемент." << std::endl;
        return -1;
    }
    
    Node1* temp = S.Top;
    int value = temp->value;
    S.Top = S.Top->next;
    delete temp;
    
    return value;
}

void Dynamic12(LinkedListStack& stack) {
    std::cout << "\n=== Задание Dynamic12 ===" << std::endl;
    
    // Проверяем, что в стеке не менее 5 элементов
    int count = 0;
    Node1* current = stack.head;
    while (current) {
        count++;
        current = current->next;
    }
    
    if (count < 5) {
        std::cout << "В стеке менее 5 элементов. Текущее количество: " << count << std::endl;
        std::cout << "Сначала добавьте элементы в стек." << std::endl;
        return;
    }
    
    std::cout << "Исходный стек: ";
    stack.print();
    
    // Создаем TStack из вершины стека
    TStack S(stack.head);
    
    std::cout << "Извлекаем 5 элементов:" << std::endl;
    for (int i = 0; i < 5; i++) {
        int val = Pop(S);
        std::cout << "Извлечен элемент " << i+1 << ": " << val << std::endl;
    }
    
    // Обновляем вершину исходного стека
    stack.head = S.Top;
    
    std::cout << "Стек после извлечения: ";
    stack.print();
    
    std::cout << "Новая вершина стека: " << stack.head;
    if (stack.head) {
        std::cout << " (значение: " << stack.head->value << ")";
    } else {
        std::cout << " (стек пуст)";
    }
    std::cout << std::endl;
}

// ===== Функции для работы с очередью =====

void inputfromkeyboardqueue(Queue& queue) {
    int n;
    std::cout << "Введите количество элементов: ";
    while (!(std::cin >> n)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Неверный ввод! Введите число: ";
    }
    if (n <= 0) {
        std::cout << "Количество должно быть положительным.\n";
        return;
    }
    for (int i = 0; i < n; i++) {
        int val;
        std::cout << "Введите значение элемента " << i + 1 << ": ";
        while (!(std::cin >> val)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Неверный ввод! Введите число: ";
        }
        queue.pushBackQueue(val);
    }
    std::cout << "Данные записаны в очередь" << std::endl;
}

void inputfromFileQueue(Queue& queue, const char* filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cout << "Ошибка открытия файла\n";
        return;
    }
    int val;
    while (file >> val) {
        queue.pushBackQueue(val);
    }
    file.close();
    std::cout << "Данные успешно считаны из файла\n";
}

void inputfromRandomQueue(Queue& queue) {
    srand(time(nullptr));
    int n;
    std::cout << "Сколько чисел добавить? ";
    while (!(std::cin >> n)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Неверный ввод! Введите число: ";
    }
    if (n <= 0) {
        std::cout << "Количество должно быть положительным.\n";
        return;
    }
    for (int i = 0; i < n; i++) {
        int val = rand() % 100 + 1;
        queue.pushBackQueue(val);
    }
    std::cout << "Случайные числа добавлены в очередь\n";
}

void AddDelShowQueue(Queue& queue) {
    int choice;
    do {
        std::cout << "\n=== Меню работы с очередью ===";
        std::cout << "\n1 - Добавить элемент в конец";
        std::cout << "\n2 - Удалить первый элемент";
        std::cout << "\n3 - Показать очередь";
        std::cout << "\n4 - Найти элемент";
        std::cout << "\n0 - Выход";
        std::cout << "\nВыбор: ";
        std::cin >> choice;
        
        switch (choice) {
            case 1: {
                int val; 
                std::cout << "Введите значение: "; 
                std::cin >> val;
                queue.pushBackQueue(val);
                break;
            }
            case 2: {
                queue.popQueue();
                std::cout << "Удален первый элемент\n";
                break;
            }
            case 3: {
                std::cout << "Очередь: ";
                queue.print();
                if (queue.head)
                    std::cout << "Начало: " << queue.head << " (значение: " << queue.head->getValue() << ")" << std::endl;
                if (queue.tail)
                    std::cout << "Конец: " << queue.tail << " (значение: " << queue.tail->getValue() << ")" << std::endl;
                break;
            }
            case 4: {
                int val;
                std::cout << "Введите значение для поиска: ";
                std::cin >> val;
                Tnode* node = queue.find(val);
                if (node) 
                    std::cout << "Элемент найден: " << node << " (значение: " << node->getValue() << ")\n";
                else 
                    std::cout << "Не найдено\n";
                break;
            }
            case 0: 
                break;
            default: 
                std::cout << "Неверный выбор\n";
        }
    } while (choice != 0);
}

// ===== Dynamic15 =====
void Dynamic15() {
    std::cout << "\n=== Задание Dynamic15 ===" << std::endl;
    
    const int SIZE = 10;
    int numbers[SIZE]; // срауз в очередь!!
    
    std::cout << "Введите 10 чисел:" << std::endl;
    for (int i = 0; i < SIZE; i++) {
        std::cout << "Число " << i+1 << ": ";
        while (!(std::cin >> numbers[i])) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Неверный ввод! Введите число: ";
        }
    }
    
    std::cout << "Исходный набор: ";
    for (int i = 0; i < SIZE; i++) {
        std::cout << numbers[i] << " ";
    }
    std::cout << std::endl;
    
    // Создаем две очереди
    Queue queue1; // для нечетных номеров (1,3,5,7,9)
    Queue queue2; // для четных номеров (2,4,6,8,10)
    
    for (int i = 0; i < SIZE; i++) {
        if (i % 2 == 0) { // Индексы 0,2,4,6,8 соответствуют номерам 1,3,5,7,9
            queue1.pushBackQueue(numbers[i]);
        } else { // Индексы 1,3,5,7,9 соответствуют номерам 2,4,6,8,10
            queue2.pushBackQueue(numbers[i]);
        }
    }
    
    std::cout << "\nПервая очередь (нечетные номера): ";
    queue1.print();
    std::cout << "Указатель на начало: " << queue1.head;
    if (queue1.head) std::cout << " (значение: " << queue1.head->value << ")";
    std::cout << "\nУказатель на конец: " << queue1.tail;
    if (queue1.tail) std::cout << " (значение: " << queue1.tail->value << ")";
    
    std::cout << "\n\nВторая очередь (четные номера): ";
    queue2.print();
    std::cout << "Указатель на начало: " << queue2.head;
    if (queue2.head) std::cout << " (значение: " << queue2.head->value << ")";
    std::cout << "\nУказатель на конец: " << queue2.tail;
    if (queue2.tail) std::cout << " (значение: " << queue2.tail->value << ")";
    std::cout << std::endl;
}