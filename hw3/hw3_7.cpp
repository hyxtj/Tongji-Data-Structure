#include <iostream>
#include <stack>
#include <string>
#include <unordered_map>
#include <vector>
#include <cmath>
#include <functional> // 包含此头文件以使用 std::function

using namespace std;

// 节点结构体
struct Node {
    char value;
    Node* left;
    Node* right;
    Node(char val) : value(val), left(nullptr), right(nullptr) {}
};

// 获取操作符优先级
int getPrecedence(char op) {
    switch (op) {
        case '+':
        case '-':
            return 1;
        case '*':
        case '/':
            return 2;
        default:
            return 0;
    }
}

// 判断字符是否是运算符
bool isOperator(char c) {
    return c == '+' || c == '-' || c == '*' || c == '/';
}

/// @brief 中缀表达式转后缀表达式
/// @param infix    中缀表达式
/// @return     后缀表达式
string infixToPostfix(const string& infix) {
    stack<char> opStack;// 运算符栈
    string postfix;// 后缀表达式
    for (char c : infix) {
        if (isalpha(c)) {
            postfix += c;
        } else if (c == '(') {// 左括号直接入栈
            opStack.push(c);
        } else if (c == ')') {// 右括号弹出栈中的运算符直到遇到左括号
            while (!opStack.empty() && opStack.top() != '(') {
                postfix += opStack.top();
                opStack.pop();
            }
            opStack.pop(); // pop '('
        } else if (isOperator(c)) {// 运算符入栈，弹出栈中优先级大于等于当前运算符的运算符
            while (!opStack.empty() && getPrecedence(opStack.top()) >= getPrecedence(c)) {
                postfix += opStack.top();
                opStack.pop();
            }
            opStack.push(c);
        }
    }
    while (!opStack.empty()) {// 将栈中剩余的运算符弹出
        postfix += opStack.top();
        opStack.pop();
    }
    return postfix;
}

/// @brief 通过后缀表达式构建表达式树
/// @param postfix 后缀表达式
/// @return  表达式树的根节点
Node* buildExpressionTree(const string& postfix) {
    stack<Node*> nodeStack;// 节点栈
    for (char c : postfix) {
        Node* newNode = new Node(c);
        if (isOperator(c)) {// 运算符节点，弹出两个节点作为左右孩子
            newNode->right = nodeStack.top(); nodeStack.pop();
            newNode->left = nodeStack.top(); nodeStack.pop();
        }
        // 操作数节点直接入栈
        nodeStack.push(newNode);
    }
    return nodeStack.top();// 栈顶即为根节点
}

// 后序输出
void printPostOrder(Node* node) {
    if (!node) return;
    printPostOrder(node->left);
    printPostOrder(node->right);
    cout << node->value;
}

// 获取树高
int getHeight(Node* node) {
    if (!node) return 0;
    return 1 + max(getHeight(node->left), getHeight(node->right));
}

// 计算表达式的值

/// @brief 计算表达式树的值
/// @param node  表达式树根节点
/// @param variables 变量映射
/// @return 表达式的值

int evaluateExpressionTree(Node* node, const unordered_map<char, int>& variables) {
    if (!node) return 0;
    if (isalpha(node->value)) {
        // 如果是变量，返回变量的值
        return variables.at(node->value);
    }
    int leftValue = evaluateExpressionTree(node->left, variables);// 递归计算左右子树的值
    int rightValue = evaluateExpressionTree(node->right, variables);
    switch (node->value) {
        // 根据运算符计算结果
        case '+': return leftValue + rightValue;
        case '-': return leftValue - rightValue;
        case '*': return leftValue * rightValue;
        case '/': return leftValue / rightValue;
    }
    return 0;
}

// 打印树

/// @brief 递归打印树
/// @param root  根节点
/// @param level 树的层级 
/// @param xPos // x坐标
/// @param maxHeight 最大高度
/// @param output  输出
void printTree(Node* root, int level, int xPos, int maxHeight, vector<string>& output) {
    if (!root || level >= 2 * maxHeight - 1) return;// 递归结束条件
    output[level][xPos] = root->value;// 将节点值放入输出中
    if (root->left) {// 递归打印左右子树
        output[level + 1][xPos - 1] = '/';
        printTree(root->left, level + 2, xPos - (1 << (maxHeight - level / 2 - 2)), maxHeight, output);
    }
    if (root->right) {
        output[level + 1][xPos + 1] = '\\';
        printTree(root->right, level + 2, xPos + (1 << (maxHeight - level / 2 - 2)), maxHeight, output);
    }
}

// 释放树内存
void deleteTree(Node* node) {
    if (!node) return;
    deleteTree(node->left);
    deleteTree(node->right);
    delete node;
}

int main() {
    string infix;
    cin >> infix;

    int n;
    cin >> n;
    unordered_map<char, int> variables;
    for (int i = 0; i < n; ++i) {
        char var;
        int value;
        cin >> var >> value;
        variables[var] = value;
    }

    string postfix = infixToPostfix(infix);
    Node* root = buildExpressionTree(postfix);
    int treeHeight = getHeight(root);

    // 打印逆波兰式
    cout << postfix << endl;

    // 初始化树的可视化输出
    int width = (1 << (treeHeight - 1)) * 2 - 1;
    vector<string> output(2 * treeHeight - 1, string(width, ' '));

    // 打印表达式树
    printTree(root, 0, width / 2, treeHeight, output);
    for (const string& line : output) {
        cout << line.substr(0, line.find_last_not_of(' ') + 1) << endl;
    }

    // 计算该表达式的值
    int result = evaluateExpressionTree(root, variables);
    cout << result << endl;

    // 释放树内存
    deleteTree(root);

    return 0;
}