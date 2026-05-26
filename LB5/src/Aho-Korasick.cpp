#include <algorithm>

#include <iostream>
#include <fstream>

#include <vector>
#include <string>
#include <unordered_map>

using namespace std;

#define MAX_TEXT_LENGTH 100000
#define MAX_PATTERNS_COUNT 3000
#define MAX_PATTERN_LENGTH 75

#ifdef LOGGING
ofstream logFile("file.log");
#endif

#ifdef VISUALIZE
#endif

struct TrieNode {
private:
    unordered_map<char, TrieNode*> childrens{};
    bool endOfWord = 0;
    vector<int> output{};
    bool haveFailureReference = 0;
    TrieNode* failureReference = nullptr;
    char edgeChar;
    TrieNode* parrent = nullptr;
public:
    TrieNode(TrieNode* parrent, char edgeChar) : edgeChar(edgeChar), parrent(parrent) {};
    TrieNode() : TrieNode(nullptr, '\n') {};

    TrieNode* getChild(char symbol) {
        auto it = childrens.find(symbol);
        if (it != childrens.end()) return it->second;
        return nullptr;
    }

    char getParentEdgeChar() {
        return edgeChar;
    }

    void setChild(char symbol, TrieNode* node) {
        childrens[symbol] = node;
    }

    void setOutput(int patternIndex) {
        output.push_back(patternIndex);
        endOfWord = true;
    }

    bool checkChild(char symbol) {
        return childrens.find(symbol) != childrens.end();
    }

    void setFailureReference(TrieNode* node) {
        failureReference = node;
        haveFailureReference = true;
    }

    TrieNode* getFailureReference() {
        return failureReference;
    }

    bool hasFailureReference() {
        return haveFailureReference;
    }

    vector<int>& getOutput() {
        return output;
    }

    unordered_map<char, TrieNode*>& getChildrens() {
        return childrens;
    }

    bool isEndOfWord() {
        return endOfWord;
    }
};

int parseInput(string& T, vector<string>& patterns) {
    int n = 0;
    if (!(cin >> T) || !(cin >> n)) {
        return 0;
    }
    for (int i = 0; i < n; i++) {
        string P; P.reserve(MAX_PATTERN_LENGTH);
        cin >> P;
        patterns.emplace_back(P);
    }
    return n;
}

TrieNode* fastBuildTrieLeaf(TrieNode* root, string& currentPattern, size_t j) {
    TrieNode* tmp = root;
    for (size_t i = j; i < currentPattern.size(); i++) {
        char& symbol = currentPattern[i];
        TrieNode* newNode = new TrieNode{tmp, symbol};
        tmp->setChild(symbol, newNode);
        tmp = newNode;
    }
    return tmp;
}

TrieNode* buildTrie(vector<string>& patterns, int n) {
    TrieNode* root = new TrieNode{};
    for (int i = 0; i < n; i++) {
        string& currentPattern = patterns[i];
        TrieNode* currentNode = root;
        for (size_t j = 0; j < currentPattern.size(); j++) {
            char& symbol = currentPattern[j];
            if (currentNode->checkChild(symbol)) {
                currentNode = currentNode->getChild(symbol);
            }
            else {
                currentNode = fastBuildTrieLeaf(currentNode, currentPattern, j);
                break;
            }
        }
        currentNode->setOutput(i);
        // to do : дозаполнить поля currentNode
    }
    return root;
}

void deleteTrie(TrieNode* node) {
    if (!node) return;

    for (auto& [symbol, child] : node->getChildrens()) {
        deleteTrie(child);
    }
    delete node;
}

void printTrie(TrieNode* node, int depth = 0) {
    if (!node) return;
    for (int i = 0; i < depth; i++) {
        cout << "  ";
    }
    if (depth == 0) {
        cout << "root";
    } else {
        cout << "├─ " << node->getParentEdgeChar();
    }
    if (node->isEndOfWord()) {
        cout << " [";
        for (size_t i = 0; i < node->getOutput().size(); i++) {
            cout << node->getOutput()[i];
            if (i < node->getOutput().size() - 1) cout << ",";
        }
        cout << "]";
    }
    cout << '\n';
    auto& children = node->getChildrens();
    for (auto& [symbol, child] : children) {
        printTrie(child, depth + 1);
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    string T; T.reserve(MAX_TEXT_LENGTH);
    vector<string> patterns; patterns.reserve(MAX_PATTERNS_COUNT);
    int n = parseInput(T, patterns);
    if (n) {
        TrieNode* root;
        root = buildTrie(patterns, n);
        printTrie(root, 0);
        deleteTrie(root);
    }
    return EXIT_SUCCESS;
}