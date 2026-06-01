#include <iostream>
#include <vector>
#include <list>
#include <memory>
#include <climits>
#include <algorithm>
#include <windows.h>
#include <string>  // Добавляем для работы со строками

using namespace std;

const long long INF = 1e18;

// Отключаем макрос max из windows.h
#ifdef max
#undef max
#endif

// ============================================================
// ФУНКЦИЯ ДЛЯ ВВОДА ДАННЫХ О ВЫПОЛНИТЕЛЕ
// ============================================================
void inputAuthorInfo() {
    string fullName;
    string group;

    cout << "\n========================================\n";
    cout << "Выполнил: Бондарь Михаил Константинович" << fullName << endl;
    cout << "Группа:020303-АИСа-о25 " << group << endl;
    cout << "========================================\n\n";

    system("pause");  // Чтобы пользователь увидел свои данные
}

// СПОСОБ А: через массивы

const int MAX_N = 100;

struct OptionA {
    int subordinates[MAX_N];
    int sub_count;
    int cost;
};

struct OfficerA {
    OptionA options[15];
    int opt_count;
    long long memo;
    bool computed;
};

OfficerA officers[MAX_N + 1];
int NA;

long long dfsA(int u) {
    if (officers[u].computed) return officers[u].memo;

    long long best = INF;

    for (int i = 0; i < officers[u].opt_count; i++) {
        OptionA& opt = officers[u].options[i];
        long long curCost = opt.cost;
        bool possible = true;

        for (int j = 0; j < opt.sub_count; j++) {
            int v = opt.subordinates[j];
            long long subCost = dfsA(v);
            if (subCost >= INF) {
                possible = false;
                break;
            }
            curCost += subCost;
        }

        if (possible && curCost < best) {
            best = curCost;
        }
    }

    officers[u].memo = best;
    officers[u].computed = true;
    return best;
}

void solveMethodA() {
    cout << "\n========================================\n";
    cout << "СПОСОБ А (массивы)\n";
    cout << "========================================\n";

    for (int i = 1; i <= NA; i++) {
        officers[i].computed = false;
        officers[i].memo = -1;
    }

    long long result = dfsA(1);

    if (result >= INF) {
        cout << "Результат: Невозможно получить лицензию\n";
    }
    else {
        cout << "Результат: " << result << " долларов\n";
    }
}

// СПОСОБ Б: через связанные списки

struct OfficerB;

struct OptionB {
    OfficerB** subordinates;
    int sub_count;
    int cost;
};

struct OfficerB {
    int id;
    OfficerB* parent;
    OfficerB** children;
    int child_count;
    OptionB* options;
    int opt_count;
    long long memo;
    bool computed;

    OfficerB(int _id) : id(_id), parent(nullptr), children(nullptr),
        child_count(0), options(nullptr), opt_count(0),
        memo(-1), computed(false) {
    }
};

OfficerB** officersB;
int NB;

void freeMemoryB() {
    for (int i = 1; i <= NB; i++) {
        if (officersB[i]) {
            if (officersB[i]->children) delete[] officersB[i]->children;
            if (officersB[i]->options) {
                for (int j = 0; j < officersB[i]->opt_count; j++) {
                    if (officersB[i]->options[j].subordinates)
                        delete[] officersB[i]->options[j].subordinates;
                }
                delete[] officersB[i]->options;
            }
            delete officersB[i];
        }
    }
    delete[] officersB;
}

long long dfsB(OfficerB* u) {
    if (u->computed) return u->memo;

    long long best = INF;

    for (int i = 0; i < u->opt_count; i++) {
        OptionB& opt = u->options[i];
        long long curCost = opt.cost;
        bool possible = true;

        for (int j = 0; j < opt.sub_count; j++) {
            long long subCost = dfsB(opt.subordinates[j]);
            if (subCost >= INF) {
                possible = false;
                break;
            }
            curCost += subCost;
        }

        if (possible && curCost < best) {
            best = curCost;
        }
    }

    u->memo = best;
    u->computed = true;
    return best;
}

void solveMethodB() {
    cout << "\n========================================\n";
    cout << "СПОСОБ Б (связанные списки)\n";
    cout << "========================================\n";

    for (int i = 1; i <= NB; i++) {
        officersB[i]->computed = false;
        officersB[i]->memo = -1;
    }

    long long result = dfsB(officersB[1]);

    if (result >= INF) {
        cout << "Результат: Невозможно получить лицензию\n";
    }
    else {
        cout << "Результат: " << result << " долларов\n";
    }

    freeMemoryB();
}

// СПОСОБ В: через STL
int NC;
vector<vector<pair<vector<int>, int>>> optionsC;
vector<int> bossC;
vector<long long> memoC;
vector<bool> computedC;

long long dfsC(int u) {
    if (computedC[u]) return memoC[u];

    long long best = INF;

    for (size_t i = 0; i < optionsC[u].size(); i++) {
        long long curCost = optionsC[u][i].second;
        bool possible = true;

        for (size_t j = 0; j < optionsC[u][i].first.size(); j++) {
            int v = optionsC[u][i].first[j];
            if (v < 1 || v > NC) {
                possible = false;
                break;
            }
            long long subCost = dfsC(v);
            if (subCost >= INF) {
                possible = false;
                break;
            }
            curCost += subCost;
        }

        if (possible && curCost < best) {
            best = curCost;
        }
    }

    computedC[u] = true;
    memoC[u] = best;
    return best;
}

void solveMethodC() {
    cout << "\n========================================\n";
    cout << "СПОСОБ В (STL)\n";
    cout << "========================================\n";

    computedC.assign(NC + 1, false);
    memoC.assign(NC + 1, -1);

    long long result = dfsC(1);

    if (result >= INF) {
        cout << "Результат: Невозможно получить лицензию\n";
    }
    else {
        cout << "Результат: " << result << " долларов\n";
    }
}

// ============================================================
// Функция ввода данных
// ============================================================
void readInput(int& N, vector<int>& boss, vector<vector<pair<vector<int>, int>>>& options) {
    cout << "Введите количество чиновников N: ";
    cin >> N;

    boss.resize(N + 1);
    boss[1] = 0;
    cout << "Введите начальников для чиновников 2.." << N << ": ";
    for (int i = 2; i <= N; i++) {
        cin >> boss[i];
    }

    options.resize(N + 1);

    for (int i = 1; i <= N; i++) {
        int k;
        cout << "Чиновник " << i << ", количество наборов: ";
        cin >> k;

        options[i].resize(k);

        for (int j = 0; j < k; j++) {
            int m;
            cout << "  Набор " << j + 1 << ", количество подчиненных: ";
            cin >> m;

            options[i][j].first.resize(m);
            if (m > 0) {
                cout << "    Номера подчиненных: ";
                for (int t = 0; t < m; t++) {
                    cin >> options[i][j].first[t];
                }
            }

            cout << "    Взятка: ";
            cin >> options[i][j].second;
        }
    }
}

// ============================================================
// Подготовка данных для каждого способа
// ============================================================
void prepareForMethodA(const vector<int>& boss, const vector<vector<pair<vector<int>, int>>>& options, int N) {
    NA = N;
    for (int i = 1; i <= N; i++) {
        officers[i].opt_count = (int)options[i].size();
        for (size_t j = 0; j < options[i].size(); j++) {
            officers[i].options[j].sub_count = (int)options[i][j].first.size();
            for (size_t t = 0; t < options[i][j].first.size(); t++) {
                officers[i].options[j].subordinates[t] = options[i][j].first[t];
            }
            officers[i].options[j].cost = options[i][j].second;
        }
    }
}

void prepareForMethodB(const vector<int>& boss, const vector<vector<pair<vector<int>, int>>>& options, int N) {
    NB = N;
    officersB = new OfficerB * [N + 1];

    for (int i = 1; i <= N; i++) {
        officersB[i] = new OfficerB(i);
    }

    for (int i = 2; i <= N; i++) {
        officersB[i]->parent = officersB[boss[i]];
        int childCnt = 0;
        for (int j = 2; j <= N; j++) {
            if (boss[j] == i) childCnt++;
        }
        officersB[i]->child_count = childCnt;
        if (childCnt > 0) {
            officersB[i]->children = new OfficerB * [childCnt];
            int idx = 0;
            for (int j = 2; j <= N; j++) {
                if (boss[j] == i) {
                    officersB[i]->children[idx++] = officersB[j];
                }
            }
        }
    }

    for (int i = 1; i <= N; i++) {
        officersB[i]->opt_count = (int)options[i].size();
        if (options[i].size() > 0) {
            officersB[i]->options = new OptionB[options[i].size()];
            for (size_t j = 0; j < options[i].size(); j++) {
                officersB[i]->options[j].sub_count = (int)options[i][j].first.size();
                if (options[i][j].first.size() > 0) {
                    officersB[i]->options[j].subordinates = new OfficerB * [options[i][j].first.size()];
                    for (size_t t = 0; t < options[i][j].first.size(); t++) {
                        int subId = options[i][j].first[t];
                        officersB[i]->options[j].subordinates[t] = officersB[subId];
                    }
                }
                else {
                    officersB[i]->options[j].subordinates = nullptr;
                }
                officersB[i]->options[j].cost = options[i][j].second;
            }
        }
        else {
            officersB[i]->options = nullptr;
        }
    }
}

void prepareForMethodC(const vector<int>& boss, const vector<vector<pair<vector<int>, int>>>& options, int N) {
    NC = N;
    optionsC = options;
    bossC = boss;
}

// ============================================================
// ГЛАВНАЯ ФУНКЦИЯ
// ============================================================
int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    // ВВОД ИНФОРМАЦИИ О ВЫПОЛНИТЕЛЕ
    inputAuthorInfo();

    cout << "========================================\n";
    cout << "    МИНИСТЕРСТВО ЧИНОВНИКОВ И ЛИЦЕНЗИЯ\n";
    cout << "========================================\n\n";

    int N;
    vector<int> boss;
    vector<vector<pair<vector<int>, int>>> options;

    readInput(N, boss, options);

    cout << "\n========================================\n";
    cout << "    ВЫЧИСЛЕНИЕ РЕЗУЛЬТАТОВ\n";
    cout << "========================================\n";

    prepareForMethodA(boss, options, N);
    solveMethodA();

    prepareForMethodB(boss, options, N);
    solveMethodB();

    prepareForMethodC(boss, options, N);
    solveMethodC();

    system("pause");
    return 0;
}