#ifndef TASK_H
#define TASK_H

#include <iostream>
#include <fstream>
#include <vector>
#include <deque>
#include <list>
#include <algorithm>
#include <iterator>
#include <string>
#include <cstdlib>
#include <ctime>
#include <sstream>

// ========== ЗАДАЧА STL2Seq3 ==========
void taskSTL2Seq3();

// ========== ЗАДАЧА STL2Seq9 ==========
void taskSTL2Seq9();

// ========== ЗАДАЧА STL2Seq28 ==========
void taskSTL2Seq28();

// ========== ЗАДАЧА STL1Iter8 ==========
void taskSTL1Iter8();

// ========== ВСПОМОГАТЕЛЬНЫЕ ФУНКЦИИ ДЛЯ ЧИСЕЛ ==========
void fillMethodMenu();
std::vector<int> readNumbersFromKeyboard();
std::vector<int> readNumbersRandom();
std::vector<int> readNumbersFromFile(const std::string& filename);
void printVector(const std::vector<int>& v);
void printDeque(const std::deque<int>& d);

// ========== ФУНКЦИИ ДЛЯ STL1Iter8 (СТРОКИ-ЧИСЛА) ==========
void fillStringsMethodMenu();
std::vector<std::string> readStringsFromKeyboard();
std::vector<std::string> readStringsRandom();
std::vector<std::string> readStringsFromFile(const std::string& filename);

#endif