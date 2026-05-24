#ifndef TASK_H
#define TASK_H

#include <iostream>
#include <fstream>
#include <vector>
#include <list>
#include <deque>
#include <algorithm>
#include <iterator>
#include <string>
#include <cstdlib>
#include <ctime>
#include <numeric>

// ========== ЗАДАЧА STL3Alg6 ==========
void taskSTL3Alg6();

// ========== ЗАДАЧА STL3Alg25 ==========
void taskSTL3Alg25();

// ========== ЗАДАЧА STL3Alg41 ==========
void taskSTL3Alg41();

// ========== ЗАДАЧА STL3Alg61 ==========
void taskSTL3Alg61();
std::string makePairString(const std::string& left, const std::string& right);

// ========== ВСПОМОГАТЕЛЬНЫЕ ФУНКЦИИ ==========
void fillMethodMenu();
std::vector<int> readNumbersFromKeyboard();
std::vector<int> readNumbersRandom();
std::vector<int> readNumbersFromFile(const std::string& filename);
void printVector(const std::vector<int>& v);
void printList(const std::list<int>& l);
void printStringDeque(const std::deque<std::string>& d);

#endif