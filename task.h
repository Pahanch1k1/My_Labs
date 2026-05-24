#ifndef TASK_H
#define TASK_H

#include <iostream>
#include <fstream>
#include <vector>
#include <set>
#include <map>
#include <string>
#include <algorithm>
#include <iterator>
#include <cstdlib>
#include <ctime>

// ========== ЗАДАЧА STL5Assoc3 ==========
void taskSTL5Assoc3();

// ========== ЗАДАЧА STL5Assoc15 ==========
void taskSTL5Assoc15();

// ========== ЗАДАЧА STL5Assoc22 ==========
void taskSTL5Assoc22();

// ========== ВСПОМОГАТЕЛЬНЫЕ ФУНКЦИИ ==========
void fillMethodMenu();
std::vector<int> readNumbersFromKeyboard();
std::vector<int> readNumbersRandom();
std::vector<int> readNumbersFromFile(const std::string& filename);
void printVector(const std::vector<int>& v);

// Функции для слов (задача 22)
void fillWordsMethodMenu();
std::vector<std::string> readWordsFromKeyboard();
std::vector<std::string> readWordsRandom();
std::vector<std::string> readWordsFromFile(const std::string& filename);
void printWordsVector(const std::vector<std::string>& v);

#endif