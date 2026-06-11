#ifndef TASK_H
#define TASK_H

#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <map>
#include <queue>
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <limits>

// ========== ЗАДАЧА 1: КОД ХЕММИНГА ==========
class HammingCode {
public:
    static void calculate(const std::string& message);
    static void calculateFromKeyboard();
    static void calculateRandom();
    static void calculateFromFile(const std::string& filename);
};

// ========== ЗАДАЧА 2: КОД ХАФФМАНА ==========
class HuffmanNode {
private:
    char ch;
    int freq;
    HuffmanNode* left;
    HuffmanNode* right;
    
public:
    // Конструкторы
    HuffmanNode(char c, int f);
    HuffmanNode(int f, HuffmanNode* l, HuffmanNode* r);
    
    // Геттеры
    char getCh() const { return ch; }
    int getFreq() const { return freq; }
    HuffmanNode* getLeft() const { return left; }
    HuffmanNode* getRight() const { return right; }
    
    // Сеттеры
    void setLeft(HuffmanNode* node) { left = node; }
    void setRight(HuffmanNode* node) { right = node; }
    
    // Методы
    bool isLeaf() const { return left == NULL && right == NULL; }
};

class HuffmanCode {
private:
    std::string text;
    std::map<char, int> freq;
    std::map<char, std::string> codes;
    HuffmanNode* root;
    
    void countFreq();
    void buildTree();
    void generateCodes(HuffmanNode* node, std::string code);
    void deleteTree(HuffmanNode* node);
    void printTree(HuffmanNode* node, int level);
    
public:
    HuffmanCode(std::string t);
    ~HuffmanCode();
    void encode();
    void decode(std::string encoded);
    void printInfo();
    int getUniformSize();
    int getHuffmanSize();
    std::string getEncoded();
};

// ========== ЗАДАЧА 3: АЗБУКА МОРЗЕ ==========
class MorseCode {
private:
    static std::map<char, std::string> getMorseMap();
public:
    static std::string encrypt(const std::string& text);
    static std::string decrypt(const std::string& morse);
};

// ========== ВСПОМОГАТЕЛЬНЫЕ ==========
void fillMethodMenu();
std::string readStringFromKeyboard();
std::string readStringRandom();
std::string readStringFromFile(const std::string& filename);
std::string readHammingFromKeyboard();
std::string readHammingRandom();
std::string readHammingFromFile(const std::string& filename);

// ========== ЗАДАНИЯ ==========
void taskHamming();
void taskHuffman();
void taskMorse();

#endif