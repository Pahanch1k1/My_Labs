#pragma once
#include <iostream>


class LinkedList;
class LinkedListStack;
class Queue;
struct TStack;

// ===== Класс Node для списка =====
class Node {
private:
    int value;
    Node* next;
public:
    Node(int val) : value(val), next(nullptr) {}
    int getValue() const { return value; }
    
    
    friend class LinkedList;
    friend void Listwork10(const LinkedList& list);
    friend void Listwork23(const LinkedList& list, int m);
    friend void Listwork60(const LinkedList& list, int m);
};

// ===== Класс LinkedList =====
class LinkedList {
private:
    Node* head;
    Node* tail;
public:
    LinkedList() : head(nullptr), tail(nullptr) {}
    
    // Конструктор копирования
    LinkedList(const LinkedList& other) : head(nullptr), tail(nullptr) {
        Node* current = other.head;
        while (current) {
            pushBack(current->value);
            current = current->next;
        }
    }
    
    // Деструктор
    ~LinkedList() {
        Node* current = head;
        while (current) {
            Node* temp = current;
            current = current->next;
            delete temp;
        }
    }

    bool isEmpty() const { return head == nullptr; }

    void pushBack(int val) {
        Node* newNode = new Node(val);
        if (isEmpty()) {
            head = tail = newNode;
        } 
        else {
            tail->next = newNode;
            tail = newNode;
        }
    }

    void print() const {
        Node* current = head;
        if (!current) {
            std::cout << "Пустой\n";
            return;
        }
        while (current) {
            std::cout << current->value << " ";
            current = current->next;
        }
        std::cout << std::endl;
    }

    Node* find(int val) const {
        Node* current = head;
        while (current && current->value != val)
            current = current->next;
        return current;
    }

    bool remove(int val) {
        if (isEmpty()) return false;
        Node* current = head;
        Node* prev = nullptr;
        while (current) {
            if (current->value == val) {
                if (!prev) {
                    head = current->next;
                    if (!head) tail = nullptr;
                } 
                else {
                    prev->next = current->next;
                    if (current == tail) tail = prev;
                }
                delete current;
                return true;
            }
            prev = current;
            current = current->next;
        }
        return false;
    }
    
    
    friend void Listwork10(const LinkedList& list);
    friend void Listwork23(const LinkedList& list, int m);
    friend void Listwork60(const LinkedList& list, int m);
};

// ===== Функции для работы со списком =====
void inputfromkeyboard(LinkedList& list);
void inputfromRandom(LinkedList& list);
void inputfromFile(LinkedList& list, const char* filename);
void AddDelFind(LinkedList& list);


void Listwork10(const LinkedList& list);
void Listwork23(const LinkedList& list, int m);
void Listwork60(const LinkedList& list, int m);

// ===== Класс Node1 для стека =====
class Node1 {
private:
    int value;
    Node1* next;
public:
    Node1(int val) : value(val), next(nullptr) {}
    int getValue() const { return value; }
    
    
    friend class LinkedListStack;
    friend int Pop(TStack& S);
    friend void Dynamic12(LinkedListStack& stack);
    friend void AddDelShowStack(LinkedListStack& stack); 
};

// ===== Класс LinkedListStack =====
class LinkedListStack {
private:
    Node1* head;
    
public:
    LinkedListStack() : head(nullptr) {}
    
    // Конструктор копирования
    LinkedListStack(const LinkedListStack& other) : head(nullptr) {
        LinkedListStack temp;
        Node1* current = other.head;
        while (current) {
            temp.push(current->getValue());
            current = current->next;
        }
        current = temp.head;
        while (current) {
            push(current->getValue());
            current = current->next;
        }
    }
    
    // Деструктор
    ~LinkedListStack() {
        Node1* current = head;
        while (current) {
            Node1* temp = current;
            current = current->next;
            delete temp;
        }
    }
    
    bool isEmpty() const { return head == nullptr; }
    
    void push(int val) {
        if (isEmpty()) {
            head = new Node1(val);
        } 
        else {
            Node1* newNode = new Node1(val);
            newNode->next = head;
            head = newNode;
        }
    }

    void print() const {
        Node1* current = head;
        while (current != nullptr) {
            std::cout << current->value << " ";
            current = current->next;
        }
        std::cout << std::endl;
    }

    void pop() {
        if (isEmpty()) {
            std::cout << "Стек пуст. Удаление невозможно." << std::endl;
            return;
        }
        Node1* temp = head;
        head = head->next;
        delete temp;
    }
    
    Node1* find(int val) const {
        Node1* current = head;
        while (current && current->value != val)
            current = current->next;
        return current;
    }
    
    
    friend void Dynamic12(LinkedListStack& stack);
    friend int Pop(TStack& S);
    friend void AddDelShowStack(LinkedListStack& stack); 
};

// ===== Функции для работы со стеком =====
void inputfromkeyboardstack(LinkedListStack& stack);
void inputfromFileStack(LinkedListStack& stack, const char* filename);
void inputfromRandomStack(LinkedListStack& stack);
void AddDelShowStack(LinkedListStack& stack);

// Задание  для стека
struct TStack {
    Node1* Top;
    TStack() : Top(nullptr) {}
    TStack(Node1* top) : Top(top) {}
};

int Pop(TStack& S);
void Dynamic12(LinkedListStack& stack);

// ===== Класс Tnode для очереди =====
class Tnode {
private:
    int value;
    Tnode* next;
public:
    Tnode(int val) : value(val), next(nullptr) {}
    int getValue() const { return value; }
    
    
    friend class Queue;
    friend void Dynamic15();
    friend void AddDelShowQueue(Queue& queue); 
};

// ===== Класс Queue =====
class Queue {
private:
    Tnode* head;
    Tnode* tail;
public:
    Queue() : head(nullptr), tail(nullptr) {}
    
    // Конструктор копирования
    Queue(const Queue& other) : head(nullptr), tail(nullptr) {
        Tnode* current = other.head;
        while (current) {
            pushBackQueue(current->getValue());
            current = current->next;
        }
    }
    
    // Деструктор
    ~Queue() {
        Tnode* current = head;
        while (current) {
            Tnode* temp = current;
            current = current->next;
            delete temp;
        }
    }

    bool isEmpty() const { return head == nullptr; }

    void pushBackQueue(int val) {
        Tnode* newNode = new Tnode(val);
        if (isEmpty()) {
            head = tail = newNode;
        } 
        else {
            tail->next = newNode;
            tail = newNode;
        }
    }

    void print() const {
        Tnode* current = head;
        if (!current) {
            std::cout << "Пустой\n";
            return;
        }
        while (current) {
            std::cout << current->value << " ";
            current = current->next;
        }
        std::cout << std::endl;
    }

    void popQueue() {
        if (isEmpty()) {
            std::cout << "Очередь пуста. Удаление невозможно." << std::endl;
            return;
        }
        Tnode* temp = head;
        head = head->next;
        delete temp;
        if (head == nullptr) tail = nullptr;
    }

    Tnode* find(int val) const {
        Tnode* current = head;
        while (current && current->value != val)
            current = current->next;
        return current;
    }
    
    
    friend void Dynamic15();
    friend void AddDelShowQueue(Queue& queue); 
};

// ===== Функции для работы с очередью =====
void inputfromkeyboardqueue(Queue& queue);
void inputfromFileQueue(Queue& queue, const char* filename);
void inputfromRandomQueue(Queue& queue);
void AddDelShowQueue(Queue& queue);


void Dynamic15();