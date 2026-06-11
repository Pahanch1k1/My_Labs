#ifndef TASK_H
#define TASK_H

#include <iostream>
#include <fstream>
#include <vector>
#include <queue>
#include <algorithm>
#include <string>
#include <climits>
#include <set>
#include <cstdlib>
#include <ctime>
#include <limits>

// ========== КЛАСС ГРАФ ==========
class Graph {
private:
    std::vector<std::vector<int> > adjacencyMatrix;
    int vertices;
    
public:
    // Конструкторы
    Graph();
    Graph(int n);
    Graph(const Graph& other);
    
    // Деструктор
    ~Graph();
    
    // Операции
    void setVertices(int n);
    int getVertices() const;
    void setEdge(int i, int j, int value);
    int getEdge(int i, int j) const;
    void clear();
    
    // Заполнение графа
    void inputFromKeyboard();
    void generateRandom();
    void readFromFile(const std::string& filename);
    
    // Вывод
    void printMatrix() const;
    void saveToFile(const std::string& filename) const;
    
    // BFS (поиск в ширину)
    std::vector<int> bfsDistances(int start) const;
    
    // Задача Graf2 - матрица инцидентности
    void buildIncidenceMatrix(const std::string& outputFilename) const;
    
    // Задача Graf5 - города с пересадками < L
    std::vector<int> findCitiesWithLessTransfers(int K, int L) const;
    
    // Задача Graf8 - города с пересадками >= L
    std::vector<int> findCitiesWithMinTransfers(int K, int L) const;
};

// ========== КЛАСС ДЛЯ МЕНЮ ==========
class Menu {
private:
    Graph graph;
    
    void printMainMenu();
    void printInputMenu();
    int getIntInput();
    
public:
    void run();
};

#endif      