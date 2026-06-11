#include "task.h"
#include <cstdlib>
#include <ctime>
#include <limits>

// ========== РЕАЛИЗАЦИЯ КЛАССА NODE ==========
Node::Node(int val) : key(val), left(NULL), right(NULL), parent(NULL), height(1) {}

// ========== РЕАЛИЗАЦИЯ КЛАССА NODESTATE ==========
NodeState::NodeState() {
    for (int i = 0; i < 3; i++) {
        count[i] = 0;
        doubleCovered[i] = 0;
    }
}

// ========== РЕАЛИЗАЦИЯ ИТЕРАТОРА ==========

IteratorRootRightLeft::IteratorRootRightLeft(Node* rootNode) : root(rootNode) {
    current = root;
}

Node* IteratorRootRightLeft::findNext(Node* node) {
    if (node == NULL) return NULL;
    

    if (node->right != NULL) {
        return node->right;
    }
    
    
    if (node->left != NULL) {
        return node->left;
    }
    
   
    Node* parent = node->parent;
    Node* child = node;
    
    while (parent != NULL) {
        
        if (parent->right == child) {
           
            if (parent->left != NULL) {
                return parent->left;
            }
           
            child = parent;
            parent = parent->parent;
            continue;
        }
        
       
        if (parent->left == child) {
            
            child = parent;
            parent = parent->parent;
            continue;
        }
    }
    
    return NULL;
}

bool IteratorRootRightLeft::hasNext() const {
    return current != NULL;
}

int IteratorRootRightLeft::next() {
    if (current == NULL) return -1;
    
    int result = current->key;
    current = findNext(current);
    
    return result;
}

// ========== РЕАЛИЗАЦИЯ КЛАССА CONVERTIBLELIST ==========

ConvertibleList::ConvertibleList() : head(NULL), tail(NULL), size(0) {}

ConvertibleList::~ConvertibleList() {
    clear();
}

void ConvertibleList::addLast(int val) {
    Node* newNode = new Node(val);
    if (head == NULL) {
        head = tail = newNode;
    } else {
        tail->right = newNode;
        newNode->left = tail;
        tail = newNode;
    }
    size++;
}

void ConvertibleList::printAsList() const {
    Node* current = head;
    while (current != NULL) {
        std::cout << current->key << " ";
        current = current->right;
    }
    std::cout << std::endl;
}

void ConvertibleList::printTreeRecursive(Node* node, int level) const {
    if (node == NULL) return;
    
    printTreeRecursive(node->right, level + 1);
    
    for (int i = 0; i < level; i++) {
        std::cout << "    ";
    }
    std::cout << node->key << std::endl;
    
    printTreeRecursive(node->left, level + 1);
}

void ConvertibleList::printAsTree() const {
    if (head == NULL) {
        std::cout << "Дерево пусто" << std::endl;
        return;
    }
    std::cout << "\nДерево (повернуто на 90° вправо):\n";
    printTreeRecursive(head, 0);
}

void ConvertibleList::clear() {
    Node* current = head;
    while (current != NULL) {
        Node* temp = current;
        current = current->right;
        delete temp;
    }
    head = tail = NULL;
    size = 0;
}

int ConvertibleList::getSize() const {
    return size;
}

Node* ConvertibleList::getHead() const {
    return head;
}

Node* ConvertibleList::buildTreeFromList(Node*& headRef, int n) {
    if (n <= 0 || headRef == NULL) {
        return NULL;
    }
    
    int leftCount = n / 2;
    int rightCount = n - leftCount - 1;
    
    Node* leftSubtree = buildTreeFromList(headRef, leftCount);
    
    Node* root = headRef;
    root->left = leftSubtree;
    if (leftSubtree != NULL) leftSubtree->parent = root;
    
    headRef = headRef->right;
    
    Node* rightSubtree = buildTreeFromList(headRef, rightCount);
    root->right = rightSubtree;
    if (rightSubtree != NULL) rightSubtree->parent = root;
    
    return root;
}

void ConvertibleList::convertToTree() {
    if (head == NULL) return;
    
    Node* currentHead = head;
    Node* newRoot = buildTreeFromList(currentHead, size);
    head = newRoot;
    tail = NULL;
}

// ========== РЕАЛИЗАЦИЯ КЛАССА AVLTREE ==========

AVLTree::AVLTree() : root(NULL), size(0) {}

AVLTree::~AVLTree() {
    clear();
}

int AVLTree::getHeight(Node* node) {
    return (node == NULL) ? 0 : node->height;
}

int AVLTree::getBalance(Node* node) {
    return (node == NULL) ? 0 : getHeight(node->right) - getHeight(node->left);
}

void AVLTree::updateHeight(Node* node) {
    if (node != NULL) {
        node->height = std::max(getHeight(node->left), getHeight(node->right)) + 1;
    }
}

Node* AVLTree::rotateRight(Node* p) {
    Node* q = p->left;
    p->left = q->right;
    if (q->right != NULL) q->right->parent = p;
    q->right = p;
    
    q->parent = p->parent;
    p->parent = q;
    
    updateHeight(p);
    updateHeight(q);
    
    return q;
}

Node* AVLTree::rotateLeft(Node* p) {
    Node* q = p->right;
    p->right = q->left;
    if (q->left != NULL) q->left->parent = p;
    q->left = p;
    
    q->parent = p->parent;
    p->parent = q;
    
    updateHeight(p);
    updateHeight(q);
    
    return q;
}

Node* AVLTree::rotateLeftRight(Node* p) {
    p->left = rotateLeft(p->left);
    return rotateRight(p);
}

Node* AVLTree::rotateRightLeft(Node* p) {
    p->right = rotateRight(p->right);
    return rotateLeft(p);
}

Node* AVLTree::balance(Node* node) {
    if (node == NULL) return NULL;
    
    updateHeight(node);
    int balanceFactor = getBalance(node);
    
    if (balanceFactor == -2) {
        if (getBalance(node->left) <= 0) {
            return rotateRight(node);
        } else {
            return rotateLeftRight(node);
        }
    }
    
    if (balanceFactor == 2) {
        if (getBalance(node->right) >= 0) {
            return rotateLeft(node);
        } else {
            return rotateRightLeft(node);
        }
    }
    
    return node;
}

Node* AVLTree::insertRecursive(Node* node, int key, Node* parent) {
    if (node == NULL) {
        size++;
        Node* newNode = new Node(key);
        newNode->parent = parent;
        return newNode;
    }
    
    if (key < node->key) {
        node->left = insertRecursive(node->left, key, node);
    } else {
        node->right = insertRecursive(node->right, key, node);
    }
    
    return balance(node);
}

void AVLTree::insert(int key) {
    root = insertRecursive(root, key, NULL);
}

void AVLTree::deleteTree(Node* node) {
    if (node == NULL) return;
    deleteTree(node->left);
    deleteTree(node->right);
    delete node;
}

void AVLTree::clear() {
    deleteTree(root);
    root = NULL;
    size = 0;
}

int AVLTree::getSize() const {
    return size;
}

void AVLTree::printTreeRecursive(Node* node, int level, std::ostream& os) const {
    if (node == NULL) return;
    
    printTreeRecursive(node->right, level + 1, os);
    
    for (int i = 0; i < level; i++) {
        os << "    ";
    }
    os << node->key << std::endl;
    
    printTreeRecursive(node->left, level + 1, os);
}

void AVLTree::print() const {
    if (root == NULL) {
        std::cout << "Дерево пусто" << std::endl;
        return;
    }
    std::cout << "\nАВЛ-дерево (повернуто на 90° вправо, h - высота):\n";
    printTreeRecursive(root, 0, std::cout);
}

void AVLTree::setParentPointersRecursive(Node* node, Node* parent) {
    if (node == NULL) return;
    node->parent = parent;
    setParentPointersRecursive(node->left, node);
    setParentPointersRecursive(node->right, node);
}

void AVLTree::updateParentPointers() {
    setParentPointersRecursive(root, NULL);
}

IteratorRootRightLeft AVLTree::getIteratorRootRightLeft() const {
    return IteratorRootRightLeft(root);
}

// ========== TASK 10: ТРИ СОСТОЯНИЯ ==========

NodeState AVLTree::solve(Node* node) {
    if (node == NULL) {
        NodeState s;
        return s;
    }
    
    NodeState left = solve(node->left);
    NodeState right = solve(node->right);
    
    NodeState res;
    
    int leftBest2 = std::min({left.count[0], left.count[1], left.count[2]});
    int rightBest2 = std::min({right.count[0], right.count[1], right.count[2]});
    
    res.count[2] = 1 + leftBest2 + rightBest2;
    
    res.doubleCovered[2] = 0;
    
    if (left.count[0] == leftBest2) res.doubleCovered[2] += left.doubleCovered[0];
    else if (left.count[1] == leftBest2) res.doubleCovered[2] += left.doubleCovered[1];
    else res.doubleCovered[2] += left.doubleCovered[2];
    

    if (right.count[0] == rightBest2) res.doubleCovered[2] += right.doubleCovered[0];
    else if (right.count[1] == rightBest2) res.doubleCovered[2] += right.doubleCovered[1];
    else res.doubleCovered[2] += right.doubleCovered[2];
    
    if (left.count[2] == leftBest2 && leftBest2 == left.count[2]) {
        res.doubleCovered[2] += 1;
    }
    if (right.count[2] == rightBest2 && rightBest2 == right.count[2]) {
        res.doubleCovered[2] += 1;
    }
    
    int leftBest0 = std::min(left.count[1], left.count[2]);
    int rightBest0 = std::min(right.count[1], right.count[2]);
    
    res.count[0] = leftBest0 + rightBest0;
    res.doubleCovered[0] = 0;
    
    if (left.count[1] == leftBest0) res.doubleCovered[0] += left.doubleCovered[1];
    else res.doubleCovered[0] += left.doubleCovered[2];
    
    if (right.count[1] == rightBest0) res.doubleCovered[0] += right.doubleCovered[1];
    else res.doubleCovered[0] += right.doubleCovered[2];
    

    int optL = left.count[2] + std::min({right.count[0], right.count[1], right.count[2]});
    int optR = right.count[2] + std::min({left.count[0], left.count[1], left.count[2]});
    
    if (optL <= optR) {
        res.count[1] = optL;
        res.doubleCovered[1] = left.doubleCovered[2];
        
        int rightBest = std::min({right.count[0], right.count[1], right.count[2]});
        if (right.count[0] == rightBest) res.doubleCovered[1] += right.doubleCovered[0];
        else if (right.count[1] == rightBest) res.doubleCovered[1] += right.doubleCovered[1];
        else res.doubleCovered[1] += right.doubleCovered[2];
        
    } else {
        res.count[1] = optR;
        res.doubleCovered[1] = right.doubleCovered[2];
        
        int leftBest = std::min({left.count[0], left.count[1], left.count[2]});
        if (left.count[0] == leftBest) res.doubleCovered[1] += left.doubleCovered[0];
        else if (left.count[1] == leftBest) res.doubleCovered[1] += left.doubleCovered[1];
        else res.doubleCovered[1] += left.doubleCovered[2];
    }
    
    
    bool leftCanHaveCamera = (left.count[2] <= left.count[0] && left.count[2] <= left.count[1]);
    bool rightCanHaveCamera = (right.count[2] <= right.count[0] && right.count[2] <= right.count[1]);
    
    if (leftCanHaveCamera && rightCanHaveCamera) {
        if (optL == left.count[2] + right.count[2] && optL <= optR) {
            res.doubleCovered[1] += 1;
        } else if (optR == left.count[2] + right.count[2] && optR < optL) {
            res.doubleCovered[1] += 1;
        }
    }
    
    return res;
}

int AVLTree::countNodesWithMultipleCoverage() {
    NodeState result = solve(root);
    int best = std::min(result.count[1], result.count[2]);
    if (result.count[1] == best) {
        return result.doubleCovered[1];
    } else {
        return result.doubleCovered[2];
    }
}

Node* AVLTree::getRoot() const {
    return root;
}

// ========== ВСПОМОГАТЕЛЬНЫЕ ФУНКЦИИ ==========

void fillMethodMenu() {
    std::cout << "\n--- Способ заполнения ---\n";
    std::cout << "1. С клавиатуры\n";
    std::cout << "2. Случайными числами\n";
    std::cout << "3. Из файла\n";
    std::cout << "Выберите способ: ";
}

std::vector<int> readNumbersFromKeyboard() {
    std::vector<int> numbers;
    int n;
    std::cout << "Введите количество элементов: ";
    std::cin >> n;
    std::cout << "Введите " << n << " целых чисел: ";
    for (int i = 0; i < n; i++) {
        int value;
        std::cin >> value;
        numbers.push_back(value);
    }
    return numbers;
}

std::vector<int> readNumbersRandom() {
    std::vector<int> numbers;
    int n;
    std::cout << "Введите количество элементов: ";
    std::cin >> n;
    for (int i = 0; i < n; i++) {
        numbers.push_back(rand() % 100);
    }
    std::cout << "Сгенерированные числа: ";
    for (int i = 0; i < n; i++) {
        std::cout << numbers[i] << " ";
    }
    std::cout << std::endl;
    return numbers;
}

std::vector<int> readNumbersFromFile(const std::string& filename) {
    std::vector<int> numbers;
    std::ifstream file(filename.c_str());
    if (!file.is_open()) {
        std::cout << "Не удалось открыть файл!" << std::endl;
        return numbers;
    }
    int value;
    while (file >> value) {
        numbers.push_back(value);
    }
    file.close();
    return numbers;
}

void printVector(const std::vector<int>& v) {
    for (size_t i = 0; i < v.size(); i++) {
        std::cout << v[i] << " ";
    }
    std::cout << std::endl;
}

// ========== ЗАДАНИЯ ==========

void taskTreeFun2() {
    std::cout << "\n=== TreeFun2 ===\n";
    std::cout << "Преобразование двусвязного списка в бинарное дерево\n";
    std::cout << "БЕЗ создания новых узлов (переиспользование памяти)\n";
    
    std::vector<int> numbers;
    int choice;
    fillMethodMenu();
    std::cin >> choice;
    
    switch (choice) {
        case 1:
            numbers = readNumbersFromKeyboard();
            break;
        case 2:
            numbers = readNumbersRandom();
            break;
        case 3: {
            std::string filename;
            std::cout << "Введите имя файла: ";
            std::cin >> filename;
            numbers = readNumbersFromFile(filename);
            break;
        }
        default:
            std::cout << "Неверный выбор!\n";
            return;
    }
    
    std::sort(numbers.begin(), numbers.end());
    
    std::cout << "\nОтсортированные числа: ";
    printVector(numbers);
    
    ConvertibleList list;
    for (size_t i = 0; i < numbers.size(); i++) {
        list.addLast(numbers[i]);
    }
    
    std::cout << "\nИсходный двусвязный список (как список): ";
    list.printAsList();
    
    list.convertToTree();
    
    std::cout << "\nПосле преобразования (как дерево):";
    list.printAsTree();
    
    std::cout << "\nРазмер: " << list.getSize() << " узлов (узлы переиспользованы, новые не создавались)" << std::endl;
}

void taskTreeFun6() {
    std::cout << "\n=== TreeFun6 ===\n";
    std::cout << "Итератор обхода дерева в порядке: корень-право-лево\n";
    std::cout << "(без использования стека и рекурсии, только через parent)\n";
    
    std::vector<int> numbers;
    int choice;
    fillMethodMenu();
    std::cin >> choice;
    
    switch (choice) {
        case 1:
            numbers = readNumbersFromKeyboard();
            break;
        case 2:
            numbers = readNumbersRandom();
            break;
        case 3: {
            std::string filename;
            std::cout << "Введите имя файла: ";
            std::cin >> filename;
            numbers = readNumbersFromFile(filename);
            break;
        }
        default:
            std::cout << "Неверный выбор!\n";
            return;
    }
    
    AVLTree tree;
    for (size_t i = 0; i < numbers.size(); i++) {
        tree.insert(numbers[i]);
    }
    
    tree.updateParentPointers();
    
    std::cout << "\nИсходное АВЛ-дерево:";
    tree.print();
    
    std::cout << "\nОбход в порядке \"корень-право-лево\" (через итератор):\n";
    IteratorRootRightLeft it = tree.getIteratorRootRightLeft();
    
    while (it.hasNext()) {
        std::cout << it.next() << " ";
    }
    std::cout << std::endl;
}

void taskTreeFun10() {
    std::cout << "\n=== TreeFun10 ===\n";
    std::cout << "Подсчет узлов, покрытых более чем одной камерой\n";
    std::cout << "(Камера покрывает узел, его родителя и детей)\n";
    
    std::vector<int> numbers;
    int choice;
    fillMethodMenu();
    std::cin >> choice;
    
    switch (choice) {
        case 1:
            numbers = readNumbersFromKeyboard();
            break;
        case 2:
            numbers = readNumbersRandom();
            break;
        case 3: {
            std::string filename;
            std::cout << "Введите имя файла: ";
            std::cin >> filename;
            numbers = readNumbersFromFile(filename);
            break;
        }
        default:
            std::cout << "Неверный выбор!\n";
            return;
    }
    
    AVLTree tree;
    for (size_t i = 0; i < numbers.size(); i++) {
        tree.insert(numbers[i]);
    }
    
    std::cout << "\nИсходное АВЛ-дерево:";
    tree.print();
    
    int result = tree.countNodesWithMultipleCoverage();
    
    std::cout << "\nКоличество узлов, покрытых более чем одной камерой: " << result << std::endl;
    std::cout << "\nПояснение: При оптимальном размещении камер,\n";
    std::cout << "это количество узлов, которые видны сразу с нескольких камер.\n";
}