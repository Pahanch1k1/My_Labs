#ifndef TASK_H
#define TASK_H

#include <iostream>
#include <fstream>
#include <cstdlib>
#include <ctime>

// ========== Класс узла двусвязного списка ==========
class Node {
private:
    int data;
    Node* next;
    Node* prev;
    
public:
    // Конструктор
    Node(int value = 0) : data(value), next(NULL), prev(NULL) {}
    
    // Геттеры
    int getData() const { return data; }
    Node* getNext() const { return next; }
    Node* getPrev() const { return prev; }
    
    // Сеттеры
    void setData(int value) { data = value; }
    void setNext(Node* node) { next = node; }
    void setPrev(Node* node) { prev = node; }
};

// ========== КЛАСС ДЛЯ ДВУСВЯЗНОГО СПИСКА ==========
class DoublyLinkedList {
private:
    Node* head;  // указатель на первый элемент
    Node* tail;  // указатель на последний элемент
    int size;    // количество элементов
    
public:
    // Конструкторы
    DoublyLinkedList();
    DoublyLinkedList(const DoublyLinkedList& other);
    
    // Деструктор
    ~DoublyLinkedList();
    
    // ===== Базовые операции со списком =====
    void addFirst(int value);
    void addLast(int value);
    void removeFirst();
    void removeLast();
    void removeNode(Node* node);
    Node* getFirst() const;
    Node* getLast() const;
    int getSize() const;
    bool isEmpty() const;
    void clear();
    
    // Вывод списка
    void print() const;
    
    // ===== Способы заполнения списка =====
    void fillFromKeyboard();
    void fillRandom(int count);
    void fillFromFile(const char* filename);
    
    // ===== ЗАДАЧА ListWork41 =====
    void printBetweenMinMax() const;
    
    // ===== ЗАДАЧА ListWork63 =====
    void writeReverseToFileAndDelete(const char* filename);
};

// ========== КЛАСС ДЛЯ ЦИКЛИЧЕСКОГО ОДНОСВЯЗНОГО СПИСКА (КОЛЬЦО) ==========
class CircularList {
private:
    Node* head;  // указатель на первый элемент
    int size;    // количество элементов
    
public:
    // Конструкторы
    CircularList();
    CircularList(const CircularList& other);
    
    // Деструктор
    ~CircularList();
    
    // ===== Базовые операции со списком =====
    void addFirst(int value);
    void addLast(int value);
    void removeNode(Node* node);
    Node* getFirst() const;
    int getSize() const;
    bool isEmpty() const;
    void clear();
    
    // Вывод списка
    void print() const;
    
    // ===== Способы заполнения списка =====
    void fillFromKeyboard();
    void fillRandom(int count);
    void fillFromFile(const char* filename);
    
    // ===== ЗАДАЧА ListWork67 =====
    void writeWithStep2AndDelete(const char* filename);
    
    // ===== ЗАДАЧА 6 =====
    void printBetweenMinMaxReverse() const;
};

// ========== ЗАДАЧА ListWork46 ==========
Node* createBarrier(Node* first, Node* last);

#endif