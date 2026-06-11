#include "task.h"

// ========== ЗАДАЧА 1: КОД ХЕММИНГА ==========

void HammingCode::calculate(const std::string& message) {
    int m = message.length();
    int r = 0;
    while (pow(2, r) < m + r + 1) {
        r++;
    }
    
    std::cout << "\n=== КОД ХЕММИНГА (вариант 10) ===\n";
    std::cout << "Сообщение: " << message << std::endl;
    std::cout << "Длина сообщения m = " << m << std::endl;
    std::cout << std::endl;
    
    std::cout << "Количество контрольных битов r = " << r << std::endl;
    std::cout << "Общая длина кода n = " << m << " + " << r << " = " << m + r << std::endl;
    std::cout << std::endl;
    
    std::cout << "ФОРМУЛА: 2^r >= m + r + 1" << std::endl;
    std::cout << "2^" << r-1 << " = " << pow(2, r-1) << " < " << m << " + " << r-1 << " + 1 = " << m + r << std::endl;
    std::cout << "2^" << r << " = " << pow(2, r) << " >= " << m << " + " << r << " + 1 = " << m + r + 1 << std::endl;
    std::cout << std::endl;
    
    std::cout << "Позиции контрольных битов: ";
    for (int i = 1; i <= m + r; i++) {
        if ((i & (i - 1)) == 0) {
            std::cout << i << " ";
        }
    }
    std::cout << std::endl;
    std::cout << std::endl;
    
    std::cout << "ИНФОРМАЦИОННЫЕ БИТЫ: ";
    for (int i = 0; i < m; i++) {
        std::cout << message[i];
        if (i < m - 1) std::cout << " ";
    }
    std::cout << std::endl;
    std::cout << std::endl;
    
    std::cout << "ОТВЕТ: n = " << m + r << ", r = " << r << std::endl;
}

void HammingCode::calculateFromKeyboard() {
    std::string message;
    std::cout << "Введите двоичное сообщение (только 0 и 1): ";
    std::cin >> message;
    
    for (size_t i = 0; i < message.length(); i++) {
        if (message[i] != '0' && message[i] != '1') {
            std::cout << "Ошибка: сообщение должно содержать только 0 и 1!" << std::endl;
            return;
        }
    }
    
    calculate(message);
}

void HammingCode::calculateRandom() {
    srand(time(NULL));
    int m = rand() % 10 + 5;
    std::string message;
    for (int i = 0; i < m; i++) {
        message += (rand() % 2) + '0';
    }
    std::cout << "Сгенерированное сообщение: " << message << std::endl;
    calculate(message);
}

void HammingCode::calculateFromFile(const std::string& filename) {
    std::ifstream file(filename.c_str());
    if (!file.is_open()) {
        std::cout << "Не удалось открыть файл: " << filename << std::endl;
        return;
    }
    
    std::string message;
    file >> message;
    file.close();
    
    for (size_t i = 0; i < message.length(); i++) {
        if (message[i] != '0' && message[i] != '1') {
            std::cout << "Ошибка: файл должен содержать только 0 и 1!" << std::endl;
            return;
        }
    }
    
    calculate(message);
}

// ========== РЕАЛИЗАЦИЯ HUFFMANNODE ==========

HuffmanNode::HuffmanNode(char c, int f) : ch(c), freq(f), left(NULL), right(NULL) {}

HuffmanNode::HuffmanNode(int f, HuffmanNode* l, HuffmanNode* r) 
    : ch('\0'), freq(f), left(l), right(r) {}

// ========== РЕАЛИЗАЦИЯ HUFFMANCODE ==========

HuffmanCode::HuffmanCode(std::string t) : text(t), root(NULL) {
    countFreq();
    buildTree();
    generateCodes(root, "");
}

HuffmanCode::~HuffmanCode() {
    deleteTree(root);
}

void HuffmanCode::countFreq() {
    for (size_t i = 0; i < text.length(); i++) {
        freq[text[i]]++;
    }
}

void HuffmanCode::buildTree() {
    auto cmp = [](HuffmanNode* a, HuffmanNode* b) { 
        return a->getFreq() > b->getFreq(); 
    };
    std::priority_queue<HuffmanNode*, std::vector<HuffmanNode*>, decltype(cmp)> pq(cmp);
    
    for (std::map<char, int>::iterator it = freq.begin(); it != freq.end(); ++it) {
        pq.push(new HuffmanNode(it->first, it->second));
    }
    
    while (pq.size() > 1) {
        HuffmanNode* l = pq.top(); pq.pop();
        HuffmanNode* r = pq.top(); pq.pop();
        HuffmanNode* parent = new HuffmanNode(l->getFreq() + r->getFreq(), l, r);
        pq.push(parent);
    }
    root = pq.top();
}

void HuffmanCode::generateCodes(HuffmanNode* node, std::string code) {
    if (node == NULL) return;
    
    if (node->isLeaf()) {
        codes[node->getCh()] = code;
    } else {
        generateCodes(node->getLeft(), code + "0");
        generateCodes(node->getRight(), code + "1");
    }
}

void HuffmanCode::deleteTree(HuffmanNode* node) {
    if (node == NULL) return;
    deleteTree(node->getLeft());
    deleteTree(node->getRight());
    delete node;
}

void HuffmanCode::printTree(HuffmanNode* node, int level) {
    if (node == NULL) return;
    
    printTree(node->getRight(), level + 1);
    
    for (int i = 0; i < level; i++) {
        std::cout << "    ";
    }
    
    if (node->isLeaf()) {
        std::cout << "'" << node->getCh() << "' (" << node->getFreq() << ")" << std::endl;
    } else {
        std::cout << "[*] (" << node->getFreq() << ")" << std::endl;
    }
    
    printTree(node->getLeft(), level + 1);
}

void HuffmanCode::printInfo() {
    std::cout << "\n=== КОД ХАФФМАНА ===\n";
    std::cout << "Исходный текст: " << text << std::endl;
    std::cout << "Длина текста: " << text.length() << " символов\n\n";
    
    std::cout << "ЧАСТОТЫ СИМВОЛОВ:\n";
    for (std::map<char, int>::iterator it = freq.begin(); it != freq.end(); ++it) {
        if (it->first == ' ') std::cout << "' ' (пробел): " << it->second << std::endl;
        else std::cout << "'" << it->first << "': " << it->second << std::endl;
    }
    
    std::cout << "\nБИНАРНЫЕ КОДЫ:\n";
    for (std::map<char, std::string>::iterator it = codes.begin(); it != codes.end(); ++it) {
        if (it->first == ' ') std::cout << "' ' (пробел): " << it->second << std::endl;
        else std::cout << "'" << it->first << "': " << it->second << std::endl;
    }
    
    std::cout << "\nДЕРЕВО ХАФФМАНА:\n";
    printTree(root, 0);
}

void HuffmanCode::encode() {
    std::cout << "\nЗАКОДИРОВАННОЕ СООБЩЕНИЕ:\n";
    for (size_t i = 0; i < text.length(); i++) {
        std::cout << codes[text[i]];
    }
    std::cout << std::endl;
}

std::string HuffmanCode::getEncoded() {
    std::string result;
    for (size_t i = 0; i < text.length(); i++) {
        result += codes[text[i]];
    }
    return result;
}

void HuffmanCode::decode(std::string encoded) {
    std::string result;
    HuffmanNode* cur = root;
    for (size_t i = 0; i < encoded.length(); i++) {
        if (encoded[i] == '0') cur = cur->getLeft();
        else cur = cur->getRight();
        
        if (cur->isLeaf()) {
            result += cur->getCh();
            cur = root;
        }
    }
    std::cout << "ДЕКОДИРОВАННОЕ СООБЩЕНИЕ: " << result << std::endl;
}

int HuffmanCode::getUniformSize() {
    return text.length() * 8;
}

int HuffmanCode::getHuffmanSize() {
    int size = 0;
    for (size_t i = 0; i < text.length(); i++) {
        size += codes[text[i]].length();
    }
    return size;
}

// ========== ЗАДАЧА 3: АЗБУКА МОРЗЕ ==========

std::map<char, std::string> MorseCode::getMorseMap() {
    std::map<char, std::string> morse;
    morse['A'] = ".-"; morse['B'] = "-..."; morse['C'] = "-.-."; morse['D'] = "-..";
    morse['E'] = "."; morse['F'] = "..-."; morse['G'] = "--."; morse['H'] = "....";
    morse['I'] = ".."; morse['J'] = ".---"; morse['K'] = "-.-"; morse['L'] = ".-..";
    morse['M'] = "--"; morse['N'] = "-."; morse['O'] = "---"; morse['P'] = ".--.";
    morse['Q'] = "--.-"; morse['R'] = ".-."; morse['S'] = "..."; morse['T'] = "-";
    morse['U'] = "..-"; morse['V'] = "...-"; morse['W'] = ".--"; morse['X'] = "-..-";
    morse['Y'] = "-.--"; morse['Z'] = "--..";
    morse['0'] = "-----"; morse['1'] = ".----"; morse['2'] = "..---"; morse['3'] = "...--";
    morse['4'] = "....-"; morse['5'] = "....."; morse['6'] = "-...."; morse['7'] = "--...";
    morse['8'] = "---.."; morse['9'] = "----.";
    morse[' '] = " ";
    return morse;
}

std::string MorseCode::encrypt(const std::string& text) {
    std::map<char, std::string> morse = getMorseMap();
    std::string result;
    std::string upper = text;
    for (size_t i = 0; i < upper.length(); i++) {
        char c = toupper(upper[i]);
        if (morse.find(c) != morse.end()) {
            result += morse[c];
            if (i != upper.length() - 1 && c != ' ') {
                result += " ";
            }
        }
    }
    return result;
}

std::string MorseCode::decrypt(const std::string& morse) {
    std::map<std::string, char> rev;
    std::map<char, std::string> m = getMorseMap();
    for (std::map<char, std::string>::iterator it = m.begin(); it != m.end(); ++it) {
        rev[it->second] = it->first;
    }
    
    std::string result;
    std::string word;
    for (size_t i = 0; i < morse.length(); i++) {
        if (morse[i] == ' ') {
            if (!word.empty()) {
                if (rev.find(word) != rev.end()) result += rev[word];
                word.clear();
            }
        } else {
            word += morse[i];
        }
    }
    if (!word.empty() && rev.find(word) != rev.end()) result += rev[word];
    return result;
}

// ========== ВСПОМОГАТЕЛЬНЫЕ ФУНКЦИИ ==========

void fillMethodMenu() {
    std::cout << "\n--- Способ ввода ---\n";
    std::cout << "1. С клавиатуры\n";
    std::cout << "2. Случайными символами\n";
    std::cout << "3. Из файла\n";
    std::cout << "Выберите: ";
}

std::string readStringFromKeyboard() {
    std::string s;
    std::cout << "Введите строку: ";
    std::cin.ignore();
    std::getline(std::cin, s);
    return s;
}

std::string readStringRandom() {
    int n;
    std::cout << "Введите длину: ";
    std::cin >> n;
    std::string s;
    for (int i = 0; i < n; i++) s += 'A' + rand() % 26;
    std::cout << "Сгенерировано: " << s << std::endl;
    return s;
}

std::string readStringFromFile(const std::string& f) {
    std::ifstream file(f.c_str());
    if (!file.is_open()) { std::cout << "Ошибка открытия файла\n"; return ""; }
    std::string s;
    std::getline(file, s);
    file.close();
    return s;
}

// ========== ЗАДАНИЯ ==========

void taskHamming() {
    std::cout << "\n=== ЗАДАЧА 1: КОД ХЕММИНГА ===\n";
    
    int choice;
    fillMethodMenu();
    std::cin >> choice;
    
    switch (choice) {
        case 1:
            HammingCode::calculateFromKeyboard();
            break;
        case 2:
            HammingCode::calculateRandom();
            break;
        case 3: {
            std::string f;
            std::cout << "Имя файла: ";
            std::cin >> f;
            HammingCode::calculateFromFile(f);
            break;
        }
        default:
            std::cout << "Неверный выбор\n";
    }
}

void taskHuffman() {
    std::cout << "\n=== ЗАДАЧА 2: КОД ХАФФМАНА ===\n";
    
    std::string text;
    int choice;
    fillMethodMenu();
    std::cin >> choice;
    
    switch (choice) {
        case 1:
            text = readStringFromKeyboard();
            break;
        case 2:
            text = readStringRandom();
            break;
        case 3: {
            std::string f;
            std::cout << "Имя файла: ";
            std::cin >> f;
            text = readStringFromFile(f);
            break;
        }
        default:
            std::cout << "Неверный выбор\n";
            return;
    }
    
    if (text.empty()) {
        std::cout << "Текст пуст!\n";
        return;
    }
    
    HuffmanCode huff(text);
    huff.printInfo();
    huff.encode();
    
    int uniform = huff.getUniformSize();
    int huffman = huff.getHuffmanSize();
    std::cout << "\n=== СРАВНЕНИЕ РАЗМЕРОВ ===\n";
    std::cout << "Равномерное кодирование (8 бит/символ): " << uniform << " бит\n";
    std::cout << "Кодирование Хаффмана: " << huffman << " бит\n";
    std::cout << "Сжатие: " << (100.0 * (uniform - huffman) / uniform) << "%\n";
    
    std::cout << "\n=== ПРОВЕРКА ДЕКОДИРОВАНИЯ ===\n";
    huff.decode(huff.getEncoded());
}

void taskMorse() {
    std::cout << "\n=== ЗАДАЧА 3: АЗБУКА МОРЗЕ ===\n";
    
    std::string text;
    int choice;
    fillMethodMenu();
    std::cin >> choice;
    
    switch (choice) {
        case 1:
            text = readStringFromKeyboard();
            break;
        case 2:
            text = readStringRandom();
            break;
        case 3: {
            std::string f;
            std::cout << "Имя файла: ";
            std::cin >> f;
            text = readStringFromFile(f);
            break;
        }
        default:
            std::cout << "Неверный выбор\n";
            return;
    }
    
    std::cout << "\nИсходный текст: " << text << std::endl;
    std::string encrypted = MorseCode::encrypt(text);
    std::cout << "Зашифровано (Морзе): " << encrypted << std::endl;
    std::string decrypted = MorseCode::decrypt(encrypted);
    std::cout << "Расшифровано: " << decrypted << std::endl;
}