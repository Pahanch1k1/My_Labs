#include "task.h"

// ========== РЕАЛИЗАЦИЯ КЛАССА GRAPH ==========

// Конструкторы
Graph::Graph() : vertices(0) {}

Graph::Graph(int n) : vertices(n) {
    adjacencyMatrix.resize(n, std::vector<int>(n, 0));
}

Graph::Graph(const Graph& other) : vertices(other.vertices) {
    adjacencyMatrix = other.adjacencyMatrix;
}

// Деструктор
Graph::~Graph() {
    clear();
}

// Операции
void Graph::setVertices(int n) {
    vertices = n;
    adjacencyMatrix.resize(n, std::vector<int>(n, 0));
}

int Graph::getVertices() const {
    return vertices;
}

void Graph::setEdge(int i, int j, int value) {
    if (i >= 0 && i < vertices && j >= 0 && j < vertices) {
        adjacencyMatrix[i][j] = value;
    }
}

int Graph::getEdge(int i, int j) const {
    if (i >= 0 && i < vertices && j >= 0 && j < vertices) {
        return adjacencyMatrix[i][j];
    }
    return 0;
}

void Graph::clear() {
    vertices = 0;
    adjacencyMatrix.clear();
}

// Заполнение с клавиатуры
void Graph::inputFromKeyboard() {
    std::cout << "Введите количество вершин: ";
    std::cin >> vertices;
    
    adjacencyMatrix.resize(vertices, std::vector<int>(vertices));
    
    std::cout << "Введите матрицу смежности (" << vertices << " x " << vertices << "):\n";
    for (int i = 0; i < vertices; i++) {
        for (int j = 0; j < vertices; j++) {
            std::cin >> adjacencyMatrix[i][j];
        }
    }
}

// Генерация случайного графа
void Graph::generateRandom() {
    std::cout << "Введите количество вершин: ";
    std::cin >> vertices;
    
    adjacencyMatrix.resize(vertices, std::vector<int>(vertices, 0));
    
    for (int i = 0; i < vertices; i++) {
        for (int j = 0; j < vertices; j++) {
            if (i != j) {
                adjacencyMatrix[i][j] = rand() % 100 < 40 ? 1 : 0;
            }
        }
    }
    
    std::cout << "\nСгенерированная матрица смежности:\n";
    printMatrix();
}

// Чтение из файла
void Graph::readFromFile(const std::string& filename) {
    std::ifstream file(filename.c_str());
    if (!file.is_open()) {
        std::cout << "Не удалось открыть файл: " << filename << std::endl;
        return;
    }
    
    file >> vertices;
    adjacencyMatrix.resize(vertices, std::vector<int>(vertices));
    
    for (int i = 0; i < vertices; i++) {
        for (int j = 0; j < vertices; j++) {
            file >> adjacencyMatrix[i][j];
        }
    }
    file.close();
}

// Вывод матрицы
void Graph::printMatrix() const {
    if (vertices == 0) {
        std::cout << "Граф пуст" << std::endl;
        return;
    }
    
    for (int i = 0; i < vertices; i++) {
        for (int j = 0; j < vertices; j++) {
            std::cout << adjacencyMatrix[i][j] << " ";
        }
        std::cout << std::endl;
    }
}

// Сохранение в файл
void Graph::saveToFile(const std::string& filename) const {
    std::ofstream file(filename.c_str());
    if (!file.is_open()) {
        std::cout << "Не удалось создать файл: " << filename << std::endl;
        return;
    }
    
    for (int i = 0; i < vertices; i++) {
        for (int j = 0; j < vertices; j++) {
            file << adjacencyMatrix[i][j];
            if (j != vertices - 1) file << " ";
        }
        file << std::endl;
    }
    file.close();
}

// BFS (поиск в ширину) для нахождения кратчайших расстояний
std::vector<int> Graph::bfsDistances(int start) const {
    if (vertices == 0 || start < 0 || start >= vertices) {
        return std::vector<int>();
    }
    
    std::vector<int> dist(vertices, -1);
    std::queue<int> q;
    
    dist[start] = 0;
    q.push(start);
    
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        
        for (int v = 0; v < vertices; v++) {
            if (adjacencyMatrix[u][v] == 1 && dist[v] == -1) {
                dist[v] = dist[u] + 1;
                q.push(v);
            }
        }
    }
    
    return dist;
}





// ========== ЗАДАЧА GRAF2 ==========
void Graph::buildIncidenceMatrix(const std::string& outputFilename) const {
    if (vertices == 0) {
        std::cout << "Граф пуст!" << std::endl;
        return;
    }
    
  
    
    // Собираем все ребра (для неориентированного графа)
    std::vector<std::pair<int, int> > edges;
    
    for (int i = 0; i < vertices; i++) {
        for (int j = i + 1; j < vertices; j++) {
            if (adjacencyMatrix[i][j] == 1) {
                edges.push_back(std::make_pair(i, j));
            }
        }
    }
    
    int m = edges.size();
    
    // Создаем матрицу инцидентности n x m
    std::vector<std::vector<int> > incidence(vertices, std::vector<int>(m, 0));
    
    // Заполняем матрицу инцидентности
    for (int edgeNum = 0; edgeNum < m; edgeNum++) {
        int u = edges[edgeNum].first;
        int v = edges[edgeNum].second;
        incidence[u][edgeNum] = 1;
        incidence[v][edgeNum] = 1;
    }
    
    // Выводим результат в файл (НОВЫЙ файл, не исходный!)
    std::ofstream outFile(outputFilename.c_str());
    if (!outFile.is_open()) {
        std::cout << "Не удалось создать выходной файл!" << std::endl;
        return;
    }
    
    outFile << vertices << " " << m << std::endl;
    for (int i = 0; i < vertices; i++) {
        for (int j = 0; j < m; j++) {
            outFile << incidence[i][j];
            if (j != m - 1) outFile << " ";
        }
        outFile << std::endl;
    }
    outFile.close();
    
    std::cout << "\nМатрица инцидентности (размер " << vertices << " x " << m << "):\n";
    for (int i = 0; i < vertices; i++) {
        for (int j = 0; j < m; j++) {
            std::cout << incidence[i][j] << " ";
        }
        std::cout << std::endl;
    }
    std::cout << "Результат сохранен в файл: " << outputFilename << std::endl;
}





// ========== ЗАДАЧА GRAF5 ==========
std::vector<int> Graph::findCitiesWithLessTransfers(int K, int L) const {
    if (vertices == 0) {
        return std::vector<int>();
    }
    
    std::vector<int> dist = bfsDistances(K);
    std::vector<int> result;
    
    for (int i = 0; i < vertices; i++) {
        if (i != K && dist[i] != -1 && dist[i] < L) {
            result.push_back(i + 1); // обратно в 1-нумерацию
        }
    }
    
    std::sort(result.begin(), result.end());
    return result;
}





// ========== ЗАДАЧА GRAF8 ==========
std::vector<int> Graph::findCitiesWithMinTransfers(int K, int L) const {
    if (vertices == 0) {
        return std::vector<int>();
    }
    
    std::vector<int> dist = bfsDistances(K);
    std::vector<int> result;
    
    for (int i = 0; i < vertices; i++) {
        if (i != K && dist[i] != -1 && dist[i] >= L) {
            result.push_back(i + 1);
        }
    }
    
    std::sort(result.begin(), result.end());
    return result;
}





// ========== РЕАЛИЗАЦИЯ КЛАССА MENU ==========

void Menu::printMainMenu() {
    std::cout << "\n========== МЕНЮ ПРОГРАММЫ ==========\n";
    std::cout << "1. Задача Graf2 (матрица инцидентности)\n";
    std::cout << "2. Задача Graf5 (города с пересадками < L)\n";
    std::cout << "3. Задача Graf8 (города с пересадками >= L, без коротких путей)\n";
    std::cout << "0. Выход\n";
    std::cout << "=====================================\n";
    std::cout << "Выберите пункт: ";
}

void Menu::printInputMenu() {
    std::cout << "\n--- Способ ввода графа ---\n";
    std::cout << "1. С клавиатуры\n";
    std::cout << "2. Случайными числами (рандом)\n";
    std::cout << "3. Из файла\n";
    std::cout << "Выберите способ: ";
}

int Menu::getIntInput() {
    int value;
    while (!(std::cin >> value)) {
        std::cout << "Ошибка! Введите число: ";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    return value;
}

void Menu::run() {
    srand(time(NULL));
    
    int choice;
    do {
        printMainMenu();
        choice = getIntInput();
        
        switch (choice) {
            case 1: {
                // Задача Graf2
                std::cout << "\n=== ЗАДАЧА Graf2 ===\n";
                std::cout << "Построение матрицы инцидентности неориентированного графа\n";
                
                int inputChoice;
                printInputMenu();
                inputChoice = getIntInput();
                
                std::string outputFilename;
                std::cout << "Введите имя выходного файла: ";
                std::cin >> outputFilename;
                
                switch (inputChoice) {
                    case 1:
                        std::cout << "\n--- Ввод с клавиатуры ---\n";
                        graph.inputFromKeyboard();
                        break;
                    case 2:
                        std::cout << "\n--- Генерация случайного графа ---\n";
                        graph.generateRandom();
                        break;
                    case 3: {
                        std::string inputFilename;
                        std::cout << "\n--- Чтение из файла ---\n";
                        std::cout << "Введите имя входного файла: ";
                        std::cin >> inputFilename;
                        graph.readFromFile(inputFilename);
                        break;
                    }
                    default:
                        std::cout << "Неверный выбор!\n";
                        continue;
                }
                
                if (graph.getVertices() == 0) {
                    std::cout << "Ошибка: граф не загружен!\n";
                    continue;
                }
                
                std::cout << "\nМатрица смежности графа:\n";
                graph.printMatrix();
                
                graph.buildIncidenceMatrix(outputFilename);
                break;
            }
            
            case 2: {
                // Задача Graf5
                std::cout << "\n=== ЗАДАЧА Graf5 ===\n";
                std::cout << "Поиск городов, достижимых менее чем с L пересадками\n";
                
                int inputChoice;
                printInputMenu();
                inputChoice = getIntInput();
                
                switch (inputChoice) {
                    case 1:
                        std::cout << "\n--- Ввод с клавиатуры ---\n";
                        graph.inputFromKeyboard();
                        break;
                    case 2:
                        std::cout << "\n--- Генерация случайного графа ---\n";
                        graph.generateRandom();
                        break;
                    case 3: {
                        std::string filename;
                        std::cout << "\n--- Чтение из файла ---\n";
                        std::cout << "Введите имя файла: ";
                        std::cin >> filename;
                        graph.readFromFile(filename);
                        break;
                    }
                    default:
                        std::cout << "Неверный выбор!\n";
                        continue;
                }
                
                if (graph.getVertices() == 0) {
                    std::cout << "Ошибка: граф не загружен!\n";
                    continue;
                }
                
                int K, L;
                std::cout << "\nВведите начальный город K (1.." << graph.getVertices() << "): ";
                std::cin >> K;
                std::cout << "Введите максимальное количество пересадок L: ";
                std::cin >> L;
                
                if (K < 1 || K > graph.getVertices()) {
                    std::cout << "Ошибка: город K должен быть от 1 до " << graph.getVertices() << std::endl;
                    continue;
                }
                
                // Выводим матрицу для наглядности
                std::cout << "\nМатрица смежности:\n";
                graph.printMatrix();
                
                // BFS для поиска расстояний
                std::vector<int> dist = graph.bfsDistances(K - 1);
                
                std::cout << "\nКратчайшие расстояния от города " << K << ":\n";
                for (int i = 0; i < graph.getVertices(); i++) {
                    if (dist[i] == -1) {
                        std::cout << "Город " << i + 1 << ": недостижим\n";
                    } else {
                        std::cout << "Город " << i + 1 << ": " << dist[i] << " пересадок\n";
                    }
                }
                
                std::vector<int> result = graph.findCitiesWithLessTransfers(K - 1, L);
                
                if (result.empty()) {
                    std::cout << "\nРезультат: -1 (нет таких городов)" << std::endl;
                } else {
                    std::cout << "\nГорода, достижимые из " << K << " менее чем с " << L << " пересадками:\n";
                    for (size_t i = 0; i < result.size(); i++) {
                        std::cout << result[i] << " ";
                    }
                    std::cout << std::endl;
                }
                break;
            }
            
            case 3: {
                // Задача Graf8
                std::cout << "\n=== ЗАДАЧА Graf8 ===\n";
                std::cout << "Поиск городов, достижимых не менее чем с L пересадками,\n";
                std::cout << "но без более коротких путей\n";
                
                int inputChoice;
                printInputMenu();
                inputChoice = getIntInput();
                
                switch (inputChoice) {
                    case 1:
                        std::cout << "\n--- Ввод с клавиатуры ---\n";
                        graph.inputFromKeyboard();
                        break;
                    case 2:
                        std::cout << "\n--- Генерация случайного графа ---\n";
                        graph.generateRandom();
                        break;
                    case 3: {
                        std::string filename;
                        std::cout << "\n--- Чтение из файла ---\n";
                        std::cout << "Введите имя файла: ";
                        std::cin >> filename;
                        graph.readFromFile(filename);
                        break;
                    }
                    default:
                        std::cout << "Неверный выбор!\n";
                        continue;
                }
                
                if (graph.getVertices() == 0) {
                    std::cout << "Ошибка: граф не загружен!\n";
                    continue;
                }
                
                int K, L;
                std::cout << "\nВведите начальный город K (1.." << graph.getVertices() << "): ";
                std::cin >> K;
                std::cout << "Введите минимальное количество пересадок L: ";
                std::cin >> L;
                
                if (K < 1 || K > graph.getVertices()) {
                    std::cout << "Ошибка: город K должен быть от 1 до " << graph.getVertices() << std::endl;
                    continue;
                }
                
                // Выводим матрицу для наглядности
                std::cout << "\nМатрица смежности:\n";
                graph.printMatrix();
                
                // BFS для поиска расстояний
                std::vector<int> dist = graph.bfsDistances(K - 1);
                
                std::cout << "\nКратчайшие расстояния от города " << K << ":\n";
                for (int i = 0; i < graph.getVertices(); i++) {
                    if (dist[i] == -1) {
                        std::cout << "Город " << i + 1 << ": недостижим\n";
                    } else {
                        std::cout << "Город " << i + 1 << ": " << dist[i] << " пересадок\n";
                    }
                }
                
                std::vector<int> result = graph.findCitiesWithMinTransfers(K - 1, L);
                
                if (result.empty()) {
                    std::cout << "\nРезультат: -1 (нет таких городов)" << std::endl;
                } else {
                    std::cout << "\nГорода, достижимые из " << K << " не менее чем с " << L << " пересадками,\n";
                    std::cout << "и более коротких путей к ним не существует:\n";
                    for (size_t i = 0; i < result.size(); i++) {
                        std::cout << result[i] << " ";
                    }
                    std::cout << std::endl;
                    std::cout << "\n(Найденные расстояния являются кратчайшими, поэтому более коротких путей нет)\n";
                }
                break;
            }
            
            case 0:
                std::cout << "До свидания!\n";
                break;
                
            default:
                std::cout << "Неверный выбор! Попробуйте снова (0-3).\n";
        }
    } while (choice != 0);
}