#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>
#include <cctype>

using namespace std;

// 字典树节点
struct TrieNode {
    TrieNode* children[26];
    int count;
    bool isEndOfWord;

    TrieNode() : count(0), isEndOfWord(false) {
        for (int i = 0; i < 26; ++i) {
            children[i] = nullptr;
        }
    }
};

// 插入单词到字典树
void insert(TrieNode* root, const string& word) {
    TrieNode* node = root;
    for (char c : word) {
        int index = c - 'a';
        if (!node->children[index]) {
            node->children[index] = new TrieNode();
        }
        node = node->children[index];
    }
    node->isEndOfWord = true;
    node->count++;
}

// 递归遍历字典树，收集单词及其出现次数
void collectWords(TrieNode* node, string& word, vector<pair<string, int>>& result) {
    if (node->isEndOfWord) {
        result.push_back({word, node->count});
    }
    for (int i = 0; i < 26; ++i) {
        if (node->children[i]) {
            word.push_back('a' + i);
            collectWords(node->children[i], word, result);
            word.pop_back();
        }
    }
}

// 处理输入文本并统计单词出现次数
void processText(istream& input, TrieNode* root) {
    string word;
    char ch;
    bool hyphen = false;

    while (input.get(ch)) {
        if (isalpha(ch)) {
            word.push_back(tolower(ch));
        } else if (ch == '-') {
            hyphen = true;
        } else if (ch == '\n' && hyphen) {
            hyphen = false;
        } else {
            if (!word.empty()) {
                insert(root, word);
                word.clear();
            }
            hyphen = false;
        }
    }

    if (!word.empty()) {
        insert(root, word);
    }
}
#define DEBUG
int main(int argc, char* argv[]) {
#ifdef DEBUG
    // 从标准输入读取文本
    TrieNode* root = new TrieNode();
    processText(cin, root);
#else
    if (argc != 2) {
        cerr << "Usage: " << argv[0] << " <filename>" << endl;
        return 1;
    }

    ifstream file(argv[1]);
    if (!file.is_open()) {
        cerr << "Error: Unable to open file " << argv[1] << endl;
        return 1;
    }

    TrieNode* root = new TrieNode();
    processText(file, root);
    file.close();
#endif

    vector<pair<string, int>> result;
    string word;
    collectWords(root, word, result);

    sort(result.begin(), result.end());

    for (const auto& entry : result) {
        cout << "<" << entry.first << ", " << entry.second << ">" << endl;
    }

    return 0;
}