#include <iostream>
#include <fstream>
#include <vector>
#include <iomanip>


// ============ Функция для задачи BackRec5 (Рюкзак) ============
void BackRec5() {
    using namespace std;
    ifstream input("backrec5.txt");
    ofstream output("output.txt");
    
    if (!input.is_open()) {
        cout << "Не удалось открыть backrec5.txt" << endl;
        return;
    }
    
    int N, Z;
    input >> N >> Z;
    
    double artifacts[N][3];
    
    for (int i = 0; i < N; i++) {
        input >> artifacts[i][1];
    }
    
    for (int i = 0; i < N; i++) {
        input >> artifacts[i][0];
        artifacts[i][2] = artifacts[i][0] / artifacts[i][1];
    }
    
    input.close();
    
    for (int i = 0; i < N - 1; i++) {
        for (int j = 0; j < N - i - 1; j++) {
            if (artifacts[j][2] < artifacts[j + 1][2]) {
                for (int t = 0; t < 3; t++) {
                    double temp = artifacts[j][t];
                    artifacts[j][t] = artifacts[j + 1][t];
                    artifacts[j + 1][t] = temp;
                }
            }
        }
    }
    
    output << "Заполнение рюкзака:" << endl;
    
    int filled = 0;
    double totalValue = 0;
    vector<int> selected;
    
    for (int i = 0; i < N && filled < Z; i++) {
        if (filled + artifacts[i][1] <= Z) {
            filled += artifacts[i][1];
            totalValue += artifacts[i][0];
            selected.push_back(i + 1);
            output << "Артефакт " << i + 1 << ": взят полностью, вес = " 
                   << artifacts[i][1] << ", ценность = " << artifacts[i][0] << endl;
        }
    }
    
    output << endl << "Суммарный вес: " << filled << " из " << Z << endl;
    output << "Общая ценность: " << totalValue << endl;
    output << "Выбранные артефакты (номера): ";
    
    for (int i = 0; i < selected.size(); i++) {
        output << selected[i];
        if (i < selected.size() - 1) output << ", ";
    }
    output << endl;
    
    cout << "Результат записан в output.txt" << endl;
}

// ============ Вспомогательная функция для задачи HomeDyn2 ============
void SolveTurtle(int **board, int **dp, int n) {
    dp[n-1][0] = board[n-1][0];
    
    for (int i = n-2; i >= 0; i--) {
        dp[i][0] = dp[i+1][0] + board[i][0];
    }
    
    for (int j = 1; j < n; j++) {
        dp[n-1][j] = dp[n-1][j-1] + board[n-1][j];
    }
    
    for (int i = n-2; i >= 0; i--) {
        for (int j = 1; j < n; j++) {
            int minVal = (dp[i+1][j] < dp[i][j-1]) ? dp[i+1][j] : dp[i][j-1];
            dp[i][j] = minVal + board[i][j];
        }
    }
}

// ============ Функция для задачи HomeDyn2 (Черепашка) ============
void HomeDyn2() {
    using namespace std;
    ifstream f1("homedyn2.txt", ios::in);
    ofstream f2("output.txt", ios::out);
    
    if (!f1.is_open()) {
        cout << "Не удалось открыть homedyn2.txt" << endl;
        return;
    }
    
    int n;
    f1 >> n;
    
    int **board, **dp;
    board = new int *[n];
    dp = new int *[n];
    
    for (int i = 0; i < n; i++) {
        board[i] = new int[n];
        dp[i] = new int[n];
    }
    
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            f1 >> board[i][j];
        }
    }
    
    f1.close();
    
    SolveTurtle(board, dp, n);
    
    int result = dp[0][n-1];
    
    f2 << result << endl;
    f2.close();
    
    cout << "Минимальная сумма: " << result << endl;
    cout << "Результат записан в output.txt" << endl;
    
    for (int i = 0; i < n; i++) {
        delete[] board[i];
        delete[] dp[i];
    }
    delete[] board;
    delete[] dp;
}

void SolveNumbers(double **dp, int K, int N) {
    dp[1][0] = K - 1; 
    dp[1][1] = 1;      

    dp[1][1] = 0;  
    dp[1][2] = 0;
    
    
    for (int i = 2; i <= N; i++) {
        
        dp[i][0] = (dp[i-1][0] + dp[i-1][1] + dp[i-1][2]) * (K - 1);
        dp[i][1] = dp[i-1][0];
        dp[i][2] = dp[i-1][1];
    }
}

// ============ Функция для задачи HomeDyn17 (K-ичные числа) ============
void HomeDyn17() {
    using namespace std;
    ifstream f1("homedyn17.txt", ios::in);
    ofstream f2("output.txt", ios::out);
    
    if (!f1.is_open()) {
        cout << "Не удалось открыть homedyn17.txt" << endl;
        return;
    }
    
    int K, N;
    f1 >> K >> N;
    f1.close();
    
    if (N <= 0) {
        cout << "N должно быть больше 0" << endl;
        f2 << "0" << endl;
        f2.close();
        return;
    }
    
    double **dp;
    dp = new double *[N + 1];
    
    for (int i = 0; i <= N; i++) {
        dp[i] = new double[3];
        // Инициализация нулями
        for (int j = 0; j < 3; j++) {
            dp[i][j] = 0;
        }
    }
    
    SolveNumbers(dp, K, N);
    
    // Общее количество N-значных K-ичных чисел с не более чем двумя нулями подряд
    double result = dp[N][0] + dp[N][1] + dp[N][2];
    
    f2 << fixed;
    f2.precision(0); // Выводим без дробной части
    f2 << result << endl;
    f2.close();
    
    cout << "Основание системы K = " << K << endl;
    cout << "Количество разрядов N = " << N << endl;
    cout << "Количество " << N << "-значных " << K << "-ичных чисел" << endl;
    cout << "без более чем двух нулей подряд: " << fixed << setprecision(0) << result << endl;
    cout << "Результат записан в output.txt" << endl;
    
    for (int i = 0; i <= N; i++) {
        delete[] dp[i];
    }
    delete[] dp;
}