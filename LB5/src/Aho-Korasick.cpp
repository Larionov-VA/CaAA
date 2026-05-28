#include <algorithm>
#include <iostream>
#include <vector>
#include <string>
#include <queue>
#include <fstream>
#include <sstream>
#include <filesystem>

using namespace std;

#define QUESTION 1 // 1 -- множественный поиск, 2 -- джокеры

#ifdef LOG
ofstream logFile("execution.log");
void logMessage(const string& msg) {
    logFile << msg << '\n';
}
#endif

#ifdef VIZ
int globalNodeIdCounter = 0;
int vizStepCounter = 0;
#endif

struct TrieNode {
    vector<pair<char, TrieNode*>> children{};
    vector<int> output{};
    TrieNode* failureReference = nullptr;
    char edgeChar;
    TrieNode* parent = nullptr;
    bool failureComputed = false;

#ifdef VIZ
    int id = globalNodeIdCounter++;
#endif

    TrieNode(
        TrieNode* parent = nullptr,
        char edgeChar = '\0'
    ) : edgeChar(edgeChar), parent(parent) {}

    TrieNode* getChild(char symbol) const {
        #ifdef LOG
        logMessage(
            "Поиск перехода по символу '" +
            string(1, symbol) + "'"
        );
        #endif
        for (const auto& [ch, node] : children) {
            if (ch == symbol) {
                #ifdef LOG
                logMessage("Переход найден");
                #endif
                return node;
            }
        }
        #ifdef LOG
        logMessage("Переход отсутствует");
        #endif
        return nullptr;
    }

    void setChild(char symbol, TrieNode* node) {
        #ifdef LOG
        logMessage(
            "Создан переход по символу '" +
            string(1, symbol) + "'"
        );
        #endif
        children.emplace_back(symbol, node);
    }

    void setOutput(int patternIndex) {
        #ifdef LOG
        logMessage(
            "Узел помечен как терминальный для шаблона #" +
            to_string(patternIndex + 1)
        );
        #endif
        output.push_back(patternIndex);
    }

    TrieNode* getFailureReference(TrieNode* root) {
        if (!failureComputed) {
            #ifdef LOG
            logMessage(
                "Вычисление суффиксной ссылки для узла '" +
                string(1, edgeChar) + "'"
            );
            #endif
            if (this == root || parent == root) {
                failureReference = root;
                #ifdef LOG
                logMessage(
                    "Суффиксная ссылка установлена в корень"
                );
                #endif
            } else {
                TrieNode* f = parent->getFailureReference(root);
                while (f != root && f->getChild(edgeChar) == nullptr) {
                    #ifdef LOG
                    logMessage(
                        "Переход по суффиксной ссылке не найден, поднимаемся выше"
                    );
                    #endif
                    f = f->failureReference;
                }
                TrieNode* child = f->getChild(edgeChar);
                failureReference = child ? child : root;
                #ifdef LOG
                if (child) {
                    logMessage(
                        "Суффиксная ссылка успешно найдена"
                    );
                } else {
                    logMessage(
                        "Суффиксная ссылка ведет в корень"
                    );
                }
                #endif
            }
            failureComputed = true;
        }
        return failureReference;
    }

    bool isEndOfWord() const {
        return !output.empty();
    }
};

#ifdef VIZ
/*
 * Функция рекурсивно обходит бор и записывает описание узлов и ребер в формате Graphviz.
 */
void writeTrieToDot(
    TrieNode* node,
    TrieNode* root,
    TrieNode* activeNode,
    ofstream& dot
) {
    if (!node) return;
    dot << "  node" << node->id << " [label=\"";
    if (node == root) {
        dot << "ROOT";
    }
    else {
        dot << node->edgeChar;
    }
    if (node->isEndOfWord()) {
        dot << "\\n[Out:";
        for (size_t i = 0; i < node->output.size(); ++i) {
            dot << " " << node->output[i] + 1;
        }
        dot << "]\"; shape=doublecircle";
    } else {
        dot << "\"; shape=circle";
    }
    if (node == activeNode) {
        dot << "; style=filled; fillcolor=palegreen";
    }
    dot << "];\n";
    for (auto& [ch, child] : node->children) {
        if (child) {
            dot
                << "  node"
                << node->id
                << " -> node"
                << child->id
                << " [label=\""
                << ch
                << "\"];\n";
            writeTrieToDot(
                child,
                root,
                activeNode,
                dot
            );
        }
    }
    if (
        node->failureComputed &&
        node->failureReference &&
        node != root
    ) {
        dot
            << "  node"
            << node->id
            << " -> node"
            << node->failureReference->id
            << " [color=red; style=dashed; constraint=false; label=\"fail\"];\n";
    }
}

/*
 * Функция генерирует .dot файл текущего состояния автомата
 * и конвертирует его в .png.
 */
void vizCurrentTrie(
    TrieNode* root,
    TrieNode* activeNode,
    const string& stageDescription
) {
    std::filesystem::create_directories("dot");
    std::filesystem::create_directories("png");
    stringstream ss;
    ss
        << "trie_step_"
        << (vizStepCounter < 10 ? "0" : "")
        << vizStepCounter;
    string baseName = ss.str();
    vizStepCounter++;
    ofstream dot("dot/" + baseName + ".dot");
    dot << "digraph Trie {\n";
    dot << "  size=\"12,8!\";\n";
    dot << "  ratio=\"fill\";\n";
    dot << "  label=\"" << stageDescription << "\";\n";
    dot << "  labelloc=\"t\";\n";
    writeTrieToDot(
        root,
        root,
        activeNode,
        dot
    );
    dot << "}\n";
    dot.close();
    string command =
        "dot -Tpng dot/" +
        baseName +
        ".dot -o png/" +
        baseName +
        ".png";
    int ret = system(command.c_str());
    (void)ret;
}
#endif

#if QUESTION == 1
/*
 * Считывание текста и набора шаблонов.
 */
int parseInput(
    string& T,
    vector<string>& patterns,
    vector<int>& patternLengths
) {
    int n = 0;
    if (!(cin >> T) || !(cin >> n)) {
        return 0;
    }
    #ifdef LOG
    logMessage("Считан текст: " + T);
    logMessage("Количество шаблонов: " + to_string(n));
    #endif
    patterns.resize(n);
    patternLengths.resize(n);
    for (int i = 0; i < n; ++i) {
        cin >> patterns[i];
        patternLengths[i] = (int)patterns[i].size();
        #ifdef LOG
        logMessage(
            "Шаблон #" +
            to_string(i + 1) +
            ": \"" +
            patterns[i] +
            "\", длина = " +
            to_string(patternLengths[i])
        );
        #endif
    }
    return n;
}
#endif


#if QUESTION == 1
/*
 * Поиск всех вхождений шаблонов.
 */
vector<pair<int, int>> searchAll(
    const string& T,
    TrieNode* root,
    const vector<int>& patternLengths
) {
    vector<pair<int, int>> occurrences;
    occurrences.reserve(T.size());
    TrieNode* state = root;
    #ifdef LOG
    logMessage("Начат поиск шаблонов");
    #endif
    for (size_t i = 0; i < T.size(); ++i) {
        char c = T[i];
        #ifdef LOG
        logMessage(
            "Позиция " +
            to_string(i) +
            ", символ '" +
            string(1, c) + "'"
        );
        #endif
        #ifdef VIZ
        string stageDesc =
            "Char: '" +
            string(1, c) +
            "', Index: " +
            to_string(i);

        vizCurrentTrie(
            root,
            state,
            stageDesc
        );
        #endif
        TrieNode* nextState = state->getChild(c);
        while (state != root && nextState == nullptr) {
            #ifdef LOG
            logMessage("Переход отсутствует, выполняется переход по суффиксной ссылке");
            #endif
            state = state->getFailureReference(root);
            nextState = state->getChild(c);
        }
        state = nextState ? nextState : root;
        #ifdef LOG
        if (state == root) {
            logMessage("Автомат перешел в корень");
        } else {
            logMessage("Переход выполнен успешно");
        }
        #endif
        TrieNode* temp = state;
        while (temp != root) {
            if (temp->isEndOfWord()) {
                #ifdef LOG
                logMessage("Найден терминальный узел");
                #endif
                for (int patIdx : temp->output) {
                    int startPos =(int)i - patternLengths[patIdx] + 2;
                    occurrences.emplace_back(startPos, patIdx + 1);
                    #ifdef LOG
                    logMessage(
                        "Найдено совпадение: шаблон #" +
                        to_string(patIdx + 1) +
                        ", позиция " +
                        to_string(startPos)
                    );
                    #endif
                }
            }
            #ifdef LOG
            logMessage(
                "Переход к следующей суффиксной ссылке"
            );
            #endif
            temp = temp->getFailureReference(root);
        }
    }
    #ifdef LOG
    logMessage("Поиск завершен, найдено совпадений: " + to_string(occurrences.size()));
    #endif
    #ifdef VIZ
    vizCurrentTrie(
        root,
        state,
        "Search finished"
    );
    #endif
    return occurrences;
}
#endif

#if QUESTION == 2
int parseInput(string& T, vector<string>& patterns, vector<int>& patternLengths,
               vector<int>& offsets, int& totalPatternLen, char& wildChar) {
    if (!(cin >> T)) return 0;
    string P;
    cin >> P >> wildChar;
    totalPatternLen = (int)P.size();
    patterns.clear();
    patternLengths.clear();
    offsets.clear();
    size_t start = 0;
    while (start < P.size()) {
        size_t pos = P.find(wildChar, start);
        if (pos == string::npos) {
            string seg = P.substr(start);
            if (!seg.empty()) {
                patterns.push_back(seg);
                patternLengths.push_back((int)seg.size());
                offsets.push_back((int)start);
            }
            break;
        }
        if (pos > start) {
            string seg = P.substr(start, pos - start);
            patterns.push_back(seg);
            patternLengths.push_back((int)seg.size());
            offsets.push_back((int)start);
        }
        start = pos + 1;
    }
    return (int)patterns.size();
}

vector<int> searchWildcard(const string& T, TrieNode* root,
                           const vector<int>& patternLengths,
                           const vector<int>& offsets,
                           int totalPatternLen) {
    vector<int> matchCounter(T.size() + 1, 0);
    int numSegments = (int)patternLengths.size();
    TrieNode* state = root;
    for (size_t i = 0; i < T.size(); ++i) {
        char c = T[i];
        TrieNode* nextState = state->getChild(c);
        while (state != root && nextState == nullptr) {
            state = state->getFailureReference(root);
            nextState = state->getChild(c);
        }
        state = nextState ? nextState : root;

        TrieNode* temp = state;
        while (temp != root) {
            if (temp->isEndOfWord()) {
                for (int patIdx : temp->output) {
                    int segEnd = (int)i;
                    int candidateStart = segEnd - patternLengths[patIdx] + 2 - offsets[patIdx];
                    if (candidateStart >= 1 &&
                        candidateStart + totalPatternLen - 1 <= (int)T.size())
                        matchCounter[candidateStart]++;
                }
            }
            temp = temp->getFailureReference(root);
        }
    }
    vector<int> result;
    for (int pos = 1; pos <= (int)T.size() - totalPatternLen + 1; ++pos)
        if (matchCounter[pos] == numSegments)
            result.push_back(pos);
    return result;
}
#endif

/*
 * Построение бора.
 */
TrieNode* buildTrie(
    const vector<string>& patterns
) {
    #ifdef LOG
    logMessage("Начато построение бора");
    #endif
    TrieNode* root = new TrieNode();
    for (int i = 0; i < (int)patterns.size(); ++i) {
    #ifdef LOG
        logMessage(
            "Добавление шаблона #" +
            to_string(i + 1) +
            ": " + patterns[i]
        );
    #endif
        const string& pat = patterns[i];
        TrieNode* cur = root;
        for (char c : pat) {
            #ifdef LOG
            logMessage(
                "Обработка символа '" +
                string(1, c) + "'"
            );
            #endif
            TrieNode* next = cur->getChild(c);
            if (!next) {
                #ifdef LOG
                logMessage("Узел отсутствует, создается новый");
                #endif
                next = new TrieNode(cur, c);
                cur->setChild(c, next);
            } else {
                #ifdef LOG
                logMessage("Узел уже существует");
                #endif
            }
            cur = next;
        }
        cur->setOutput(i);
        #ifdef LOG
        logMessage("Шаблон успешно добавлен");
        #endif
    }
    #ifdef LOG
    logMessage("Построение бора завершено");
    #endif
    #ifdef VIZ
    vizCurrentTrie(root, root, "Trie construction finished");
    #endif
    return root;
}

/*
 * Удаление бора.
 */
void deleteTrie(TrieNode* root) {
    if (!root) return;
    #ifdef LOG
    logMessage("Начато удаление бора");
    #endif
    queue<TrieNode*> q;
    q.push(root);
    while (!q.empty()) {
        TrieNode* current = q.front();
        q.pop();
        for (auto& [c, child] : current->children) {
            if (child) {
                q.push(child);
            }
        }
        #ifdef LOG
        logMessage("Удаление узла");
        #endif
        delete current;
    }
    #ifdef LOG
    logMessage("Удаление бора завершено");
    #endif
}

/*
 * Точка входа.
 */
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    #ifdef LOG
    logMessage("Запуск программы");
    logMessage("Режим QUESTION = " + to_string(QUESTION));
    #endif
    string T;
    vector<string> patterns;
    vector<int> patternLengths;
    #if QUESTION == 1
    int n = parseInput(T, patterns, patternLengths);
    #ifdef LOG
    logMessage("parseInput завершен, считано шаблонов: " + to_string(n));
    #endif
    if (n == 0) {
        #ifdef LOG
        logMessage("Входные данные отсутствуют");
        #endif
        return 0;
    }
    TrieNode* root = buildTrie(patterns);
    #ifdef LOG
    logMessage("Бор успешно построен");
    #endif
    auto matches = searchAll(T, root, patternLengths);
    #ifdef LOG
    logMessage("Начата сортировка результатов");
    #endif
    sort(matches.begin(), matches.end());
    #ifdef LOG
    logMessage("Вывод результатов");
    #endif
    for (auto& [pos, patNum] : matches) {
        #ifdef LOG
        logMessage(
            "Вывод: позиция = " +
            to_string(pos) +
            ", шаблон = " +
            to_string(patNum)
        );
        #endif
        cout << pos << ' ' << patNum << '\n';
    }
    deleteTrie(root);
    #endif
    #if QUESTION == 2
    vector<int> offsets;
    char wildChar;
    int totalPatternLen = 0;
    int n = parseInput(T, patterns, patternLengths, offsets, totalPatternLen, wildChar);
    if (n == 0) return 0;
    TrieNode* root = buildTrie(patterns);
    vector<int> positions = searchWildcard(T, root, patternLengths, offsets, totalPatternLen);
    for (int pos : positions) {
        cout << pos << '\n';
    }
    deleteTrie(root);
    #endif
    #ifdef LOG
    logMessage("Программа завершена");
    logFile.close();
    #endif
    return 0;
}