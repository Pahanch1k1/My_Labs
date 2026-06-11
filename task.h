#ifndef TASK_H
#define TASK_H

#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <string>
#include <cmath>

// ========== КЛАСС УЗЛА ==========
class Node {
public:
    int key;
    Node* left;
    Node* right;
    Node* parent;
    int height;
    
    Node(int val);
};

// ========== КЛАСС ИТЕРАТОРА (без стека и рекурсии, только parent) ==========
class IteratorRootRightLeft {
private:
    Node* current;
    Node* root;
    
    Node* findNext(Node* node);
    
public:
    IteratorRootRightLeft(Node* rootNode);
    bool hasNext() const;
    int next();
};

// ========== КЛАСС ДЛЯ КАМЕР (СОСТОЯНИЯ) ==========
class NodeState {
public:
    int count[3];         // количество камер для состояний 0,1,2
    int doubleCovered[3]; // количество узлов с ≥2 камерами для состояний 0,1,2
    
    NodeState();
};

// ========== КЛАСС ДВУСВЯЗНОГО СПИСКА ==========
class ConvertibleList {
private:
    Node* head;
    Node* tail;
    int size;
    
    Node* buildTreeFromList(Node*& headRef, int n);
    void printTreeRecursive(Node* node, int level) const;
    
public:
    ConvertibleList();
    ~ConvertibleList();
    
    void addLast(int val);
    void printAsList() const;
    void printAsTree() const;
    int getSize() const;
    Node* getHead() const;
    void clear();
    void convertToTree();
};

// ========== КЛАСС АВЛ-ДЕРЕВА ==========
class AVLTree {
private:
    Node* root;
    int size;
    
    int getHeight(Node* node);
    int getBalance(Node* node);
    void updateHeight(Node* node);
    
    Node* rotateRight(Node* p);
    Node* rotateLeft(Node* p);
    Node* rotateLeftRight(Node* p);
    Node* rotateRightLeft(Node* p);
    
    Node* balance(Node* node);
    Node* insertRecursive(Node* node, int key, Node* parent);
    void deleteTree(Node* node);
    void printTreeRecursive(Node* node, int level, std::ostream& os) const;
    void setParentPointersRecursive(Node* node, Node* parent);
    
    NodeState solve(Node* node);
    
public:
    AVLTree();
    ~AVLTree();
    
    void insert(int key);
    void clear();
    int getSize() const;
    void print() const;
    
    IteratorRootRightLeft getIteratorRootRightLeft() const;
    int countNodesWithMultipleCoverage();
    
    Node* getRoot() const;
    void updateParentPointers();
};

// ========== ВСПОМОГАТЕЛЬНЫЕ ФУНКЦИИ ==========
void fillMethodMenu();
std::vector<int> readNumbersFromKeyboard();
std::vector<int> readNumbersRandom();
std::vector<int> readNumbersFromFile(const std::string& filename);
void printVector(const std::vector<int>& v);

// ========== ЗАДАНИЯ ==========
void taskTreeFun2();
void taskTreeFun6();
void taskTreeFun10();

#endif