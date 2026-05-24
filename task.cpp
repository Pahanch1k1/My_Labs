#include "task.h"
#include <vector>



// ========== Реализация DoublyLinkedList ==========



DoublyLinkedList::DoublyLinkedList() : head(NULL), tail(NULL), size(0) {}

DoublyLinkedList::DoublyLinkedList(const DoublyLinkedList& other) : head(NULL), tail(NULL), size(0) {
    Node* current = other.head;
    while (current != NULL) {
        addLast(current->getData());
        current = current->getNext();
    }
}

DoublyLinkedList::~DoublyLinkedList() {
    clear();
}

void DoublyLinkedList::addFirst(int value) {
    Node* newNode = new Node(value);
    if (head == NULL) {
        head = tail = newNode;
    } else {
        newNode->setNext(head);
        head->setPrev(newNode);
        head = newNode;
    }
    size++;
}

void DoublyLinkedList::addLast(int value) {
    Node* newNode = new Node(value);
    if (tail == NULL) {
        head = tail = newNode;
    } else {
        newNode->setPrev(tail);
        tail->setNext(newNode);
        tail = newNode;
    }
    size++;
}

void DoublyLinkedList::removeFirst() {
    if (head == NULL) return;
    Node* temp = head;
    head = head->getNext();
    if (head != NULL) {
        head->setPrev(NULL);
    } else {
        tail = NULL;
    }
    delete temp;
    size--;
}

void DoublyLinkedList::removeLast() {
    if (tail == NULL) return;
    Node* temp = tail;
    tail = tail->getPrev();
    if (tail != NULL) {
        tail->setNext(NULL);
    } else {
        head = NULL;
    }
    delete temp;
    size--;
}

void DoublyLinkedList::removeNode(Node* node) {
    if (node == NULL) return;
    if (node == head) {
        removeFirst();
        return;
    }
    if (node == tail) {
        removeLast();
        return;
    }
    node->getPrev()->setNext(node->getNext());
    node->getNext()->setPrev(node->getPrev());
    delete node;
    size--;
}

Node* DoublyLinkedList::getFirst() const {
    return head;
}

Node* DoublyLinkedList::getLast() const {
    return tail;
}

int DoublyLinkedList::getSize() const {
    return size;
}

bool DoublyLinkedList::isEmpty() const {
    return size == 0;
}

void DoublyLinkedList::clear() {
    while (head != NULL) {
        Node* temp = head;
        head = head->getNext();
        delete temp;
    }
    tail = NULL;
    size = 0;
}

void DoublyLinkedList::print() const {
    Node* current = head;
    while (current != NULL) {
        std::cout << current->getData() << " ";
        current = current->getNext();
    }
    std::cout << std::endl;
}

void DoublyLinkedList::fillFromKeyboard() {
    clear();
    int n;
    std::cout << "Введите количество элементов: ";
    std::cin >> n;
    std::cout << "Введите " << n << " целых чисел: ";
    for (int i = 0; i < n; i++) {
        int value;
        std::cin >> value;
        addLast(value);
    }
}

void DoublyLinkedList::fillRandom(int count) {
    clear();
    for (int i = 0; i < count; i++) {
        addLast(rand() % 201 - 100);
    }
}

void DoublyLinkedList::fillFromFile(const char* filename) {
    clear();
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cout << "Не удалось открыть файл!" << std::endl;
        return;
    }
    int value;
    while (file >> value) {
        addLast(value);
    }
    file.close();
}




// ==================== ЗАДАЧА ListWork41 ====================



void DoublyLinkedList::printBetweenMinMax() const {
    if (head == NULL || head->getNext() == NULL) {
        std::cout << "Недостаточно элементов для выполнения задачи" << std::endl;
        return;
    }
    
    // Сохраняем все значения в вектор
    std::vector<int> values;
    Node* current = head;
    while (current != NULL) {
        values.push_back(current->getData());
        current = current->getNext();
    }
    
    // Находим индексы минимального и максимального элементов
    int minIndex = 0;
    int maxIndex = 0;
    for (int i = 1; i < values.size(); i++) {
        if (values[i] < values[minIndex]) {
            minIndex = i;
        }
        if (values[i] > values[maxIndex]) {
            maxIndex = i;
        }
    }
    
    std::cout << "Элементы между минимумом (" << values[minIndex] 
              << ") и максимумом (" << values[maxIndex] << "): ";
    
    // Выводим элементы между ними
    int start = minIndex;
    int end = maxIndex;
    if (minIndex > maxIndex) {
        start = maxIndex;
        end = minIndex;
    }
    
    for (int i = start + 1; i < end; i++) {
        std::cout << values[i] << " ";
    }
    
    std::cout << std::endl;
}




// ==================== ЗАДАЧА ListWork63 ====================



void DoublyLinkedList::writeReverseToFileAndDelete(const char* filename) {
    if (head == NULL) {
        std::cout << "Список пуст!" << std::endl;
        return;
    }
    
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cout << "Не удалось создать файл!" << std::endl;
        return;
    }
    
    while (tail != NULL) {
        file << tail->getData();
        if (tail->getPrev() != NULL) {
            file << " ";
        }
        removeLast();
    }
    file.close();
    std::cout << "Список выведен в файл '" << filename 
              << "' в обратном порядке и очищен" << std::endl;
}



// ============================================================
// ========== Реализация CircularList ==========
// ============================================================




CircularList::CircularList() : head(NULL), size(0) {}

CircularList::CircularList(const CircularList& other) : head(NULL), size(0) {
    if (other.head == NULL) return;
    
    Node* current = other.head;
    do {
        addLast(current->getData());
        current = current->getNext();
    } while (current != other.head);
}

CircularList::~CircularList() {
    clear();
}

void CircularList::addFirst(int value) {
    Node* newNode = new Node(value);
    if (head == NULL) {
        head = newNode;
        newNode->setNext(head);
    } else {
        Node* current = head;
        while (current->getNext() != head) {
            current = current->getNext();
        }
        newNode->setNext(head);
        head = newNode;
        current->setNext(head);
    }
    size++;
}

void CircularList::addLast(int value) {
    Node* newNode = new Node(value);
    if (head == NULL) {
        head = newNode;
        newNode->setNext(head);
    } else {
        Node* current = head;
        while (current->getNext() != head) {
            current = current->getNext();
        }
        current->setNext(newNode);
        newNode->setNext(head);
    }
    size++;
}

void CircularList::removeNode(Node* node) {
    if (head == NULL || node == NULL) return;
    
    if (size == 1 && head == node) {
        delete head;
        head = NULL;
        size = 0;
        return;
    }
    
    Node* current = head;
    Node* prev = NULL;
    
    do {
        if (current == node) {
            if (prev == NULL) {
                Node* last = head;
                while (last->getNext() != head) {
                    last = last->getNext();
                }
                head = head->getNext();
                last->setNext(head);
            } else {
                prev->setNext(current->getNext());
            }
            delete current;
            size--;
            return;
        }
        prev = current;
        current = current->getNext();
    } while (current != head);
}

Node* CircularList::getFirst() const {
    return head;
}

int CircularList::getSize() const {
    return size;
}

bool CircularList::isEmpty() const {
    return size == 0;
}

void CircularList::clear() {
    if (head == NULL) return;
    
    Node* current = head;
    Node* nextNode = NULL;
    
    do {
        nextNode = current->getNext();
        delete current;
        current = nextNode;
    } while (current != head);
    
    head = NULL;
    size = 0;
}

void CircularList::print() const {
    if (head == NULL) {
        std::cout << "Список пуст" << std::endl;
        return;
    }
    
    Node* current = head;
    do {
        std::cout << current->getData() << " ";
        current = current->getNext();
    } while (current != head);
    std::cout << std::endl;
}

void CircularList::fillFromKeyboard() {
    clear();
    int n;
    std::cout << "Введите количество элементов: ";
    std::cin >> n;
    std::cout << "Введите " << n << " целых чисел: ";
    for (int i = 0; i < n; i++) {
        int value;
        std::cin >> value;
        addLast(value);
    }
}

void CircularList::fillRandom(int count) {
    clear();
    for (int i = 0; i < count; i++) {
        addLast(rand() % 201 - 100);
    }
}

void CircularList::fillFromFile(const char* filename) {
    clear();
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cout << "Не удалось открыть файл!" << std::endl;
        return;
    }
    int value;
    while (file >> value) {
        addLast(value);
    }
    file.close();
}




// ==================== ЗАДАЧА ListWork67 ====================



void CircularList::writeWithStep2AndDelete(const char* filename) {
    if (head == NULL) {
        std::cout << "Список пуст!" << std::endl;
        return;
    }
    
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cout << "Не удалось создать файл!" << std::endl;
        return;
    }
    
    std::vector<int> values;
    Node* current = head;
    for (int i = 0; i < size; i++) {
        values.push_back(current->getData());
        current = current->getNext();
    }
    
    std::vector<bool> deleted;
    for (int i = 0; i < size; i++) {
        deleted.push_back(false);
    }
    
    int remaining = size;
    int index = 0;
    bool first = true;
    
    while (remaining > 0) {
        while (deleted[index]) {
            index = (index + 1) % size;
        }
        
        if (!first) {
            file << " ";
        }
        file << values[index];
        first = false;
        
        deleted[index] = true;
        remaining--;
        
        if (remaining == 0) break;
        
        int steps = 0;
        while (steps < 2) {
            index = (index + 1) % size;
            if (!deleted[index]) {
                steps++;
            }
        }
    }
    
    file.close();
    clear();
    
    std::cout << "Кольцо выведено в файл '" << filename 
              << "' с шагом 2 и очищено" << std::endl;
}




// ==================== ЗАДАЧА 6 ====================



void CircularList::printBetweenMinMaxReverse() const {
    if (head == NULL || size < 2) {
        std::cout << "Недостаточно элементов для выполнения задачи" << std::endl;
        return;
    }
    
    std::vector<int> values;
    Node* current = head;
    for (int i = 0; i < size; i++) {
        values.push_back(current->getData());
        current = current->getNext();
    }
    
    int minIndex = 0;
    int maxIndex = 0;
    for (int i = 1; i < size; i++) {
        if (values[i] < values[minIndex]) {
            minIndex = i;
        }
        if (values[i] > values[maxIndex]) {
            maxIndex = i;
        }
    }
    
    int left = minIndex;
    int right = maxIndex;
    if (minIndex > maxIndex) {
        left = maxIndex;
        right = minIndex;
    }
    
    std::cout << "Числа между наименьшим (" << values[minIndex] 
              << ") и наибольшим (" << values[maxIndex] << ") в обратном порядке: ";
    
    for (int i = right - 1; i > left; i--) {
        std::cout << values[i] << " ";
    }
    std::cout << std::endl;
}






// ========== ЗАДАЧА ListWork46 ==========






Node* createBarrier(Node* first, Node* last) {
    Node* barrier = new Node(0);
    
    if (first == NULL && last == NULL) {
        barrier->setNext(barrier);
        barrier->setPrev(barrier);
    } else {
        barrier->setNext(first);
        barrier->setPrev(last);
    }
    
    return barrier;
}