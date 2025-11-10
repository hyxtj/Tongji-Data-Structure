// #include <iostream>
// #include <string>
// #include <cctype>

// // 自定义栈类
// template<typename T>
// class Stack {
// private:
//     static const int MAX_SIZE = 10000;  // 最大栈大小
//     T data[MAX_SIZE];
//     int top;

// public:
//     Stack() : top(-1) {}

//     bool isEmpty() {
//         return top == -1;
//     }

//     bool isFull() {
//         return top == MAX_SIZE - 1;
//     }

//     void push(T value) {
//         if (isFull()) {
//             std::cerr << "Stack overflow" << std::endl;
//             return;
//         }
//         data[++top] = value;
//     }

//     T pop() {
//         if (isEmpty()) {
//             std::cerr << "Stack underflow" << std::endl;
//             return T();
//         }
//         return data[top--];
//     }

//     T peek() {
//         if (isEmpty()) {
//             std::cerr << "Stack is empty" << std::endl;
//             return T();
//         }
//         return data[top];
//     }
// };

// // 函数声明
// bool evaluateExpression(const std::string &expression);
// bool performOperation(bool left, bool right, char op);
// bool parseValue(char c);
// int precedence(char op);

// // 主函数
// int main() {
//     std::string expression;
//     int i = 0;
//     while (std::getline(std::cin, expression)) {
//         if (expression.empty()) continue;  // 忽略空行
//         bool result = evaluateExpression(expression);
//         std::cout << "Expression " << (i+1) << ": " << (result ? "V" : "F") << std::endl;
//         i++;
//     }

//     return 0;
// }

// // 评估布尔表达式的函数
// bool evaluateExpression(const std::string &expression) {
//     Stack<bool> values;
//     Stack<char> ops;

//     for (size_t i = 0; i < expression.size(); ++i) {
//         if (std::isspace(expression[i])) {
//             continue;  // 跳过空格
//         }

//         if (expression[i] == 'V' || expression[i] == 'F') {
//             values.push(parseValue(expression[i]));
//         } else if (expression[i] == '(') {
//             ops.push(expression[i]);
//         } else if (expression[i] == ')') {
//             while (!ops.isEmpty() && ops.peek() != '(') {
//                 char op = ops.pop();
//                 bool val1 = values.pop();
//                 if (op == '!') {
//                     values.push(!val1);
//                 } else {
//                     bool val2 = values.pop();
//                     values.push(performOperation(val2, val1, op));
//                 }
//             }
//             if (!ops.isEmpty()) {
//                 ops.pop();  // 弹出 '('
//             } else {
//                 std::cerr << "Error: Unmatched parenthesis" << std::endl;
//                 return false; // 或者根据规则返回一个默认值
//             }
//         } else if (expression[i] == '&' || expression[i] == '|' || expression[i] == '!') {
//             while (!ops.isEmpty() && precedence(ops.peek()) >= precedence(expression[i])) {
//                 char op = ops.pop();
//                 bool val1 = values.pop();
//                 if (op == '!') {
//                     values.push(!val1);
//                 } else {
//                     bool val2 = values.pop();
//                     values.push(performOperation(val2, val1, op));
//                 }
//             }
//             ops.push(expression[i]);
//         }
//     }

//     while (!ops.isEmpty()) {
//         char op = ops.pop();
//         bool val1 = values.pop();
//         if (op == '!') {
//             values.push(!val1);
//         } else {
//             bool val2 = values.pop();
//             values.push(performOperation(val2, val1, op));
//         }
//     }

//     return values.isEmpty() ? false : values.pop();
// }

// // 进行逻辑操作
// bool performOperation(bool left, bool right, char op) {
//     switch (op) {
//         case '&': return left && right;
//         case '|': return left || right;
//         default: return false;
//     }
// }

// // 将字符转换为布尔值
// bool parseValue(char c) {
//     return c == 'V';
// }

// // 返回运算符的优先级
// int precedence(char op) {
//     if (op == '!') return 3;
//     if (op == '&') return 2;
//     if (op == '|') return 1;
//     return 0;
// }



#include <iostream>
#include <string>
#include <cctype>

// 自定义栈类
template<typename T>
class Stack {
private:
    static const int MAX_SIZE = 10000;  // 最大栈大小
    T data[MAX_SIZE];
    int top;

public:
    Stack() : top(-1) {}

    bool isEmpty() {
        return top == -1;
    }

    bool isFull() {
        return top == MAX_SIZE - 1;
    }

    void push(T value) {
        if (isFull()) {
            std::cerr << "Stack overflow" << std::endl;
            return;
        }
        data[++top] = value;
    }

    T pop() {
        if (isEmpty()) {
            std::cerr << "Stack underflow" << std::endl;
            return T();
        }
        return data[top--];
    }

    T peek() {
        if (isEmpty()) {
            std::cerr << "Stack is empty" << std::endl;
            return T();
        }
        return data[top];
    }
};

// 函数声明
bool evaluateExpression(const std::string &expression);
bool performOperation(bool left, bool right, char op);
bool parseValue(char c);
int precedence(char op);

// 主函数
int main() {
    std::string expression;
    int i = 0;
    while (std::getline(std::cin, expression)) {
        if (expression.empty()) continue;  // 忽略空行
        bool result = evaluateExpression(expression);
        std::cout << "Expression " << (i+1) << ": " << (result ? "V" : "F") << std::endl;
        i++;
    }

    return 0;
}

// 评估布尔表达式的函数
bool evaluateExpression(const std::string &expression) {
    Stack<bool> values;
    Stack<char> ops;

    for (size_t i = 0; i < expression.size(); ++i) {
        if (std::isspace(expression[i])) {
            continue;  // 跳过空格
        }

        if (expression[i] == 'V' || expression[i] == 'F') {
            values.push(parseValue(expression[i]));
        } else if (expression[i] == '(') {
            ops.push(expression[i]);
        } else if (expression[i] == ')') {
            while (!ops.isEmpty() && ops.peek() != '(') {
                char op = ops.pop();
                bool val1 = values.pop();
                if (op == '!') {
                    values.push(!val1);
                } else {
                    bool val2 = values.pop();
                    values.push(performOperation(val2, val1, op));
                }
            }
            if (!ops.isEmpty()) {
                ops.pop();  // 弹出 '('
            } else {
                std::cerr << "Error: Unmatched parenthesis" << std::endl;
                return false; // 或者根据规则返回一个默认值
            }
        } else if (expression[i] == '&' || expression[i] == '|' || expression[i] == '!') {
            while (!ops.isEmpty() && precedence(ops.peek()) > precedence(expression[i])) {
                char op = ops.pop();
                bool val1 = values.pop();
                if (op == '!') {
                    values.push(!val1);
                } else {
                    bool val2 = values.pop();
                    values.push(performOperation(val2, val1, op));
                }
            }
            ops.push(expression[i]);
        }
    }

    while (!ops.isEmpty()) {
        char op = ops.pop();
        bool val1 = values.pop();
        if (op == '!') {
            values.push(!val1);
        } else {
            bool val2 = values.pop();
            values.push(performOperation(val2, val1, op));
        }
    }

    return values.isEmpty() ? false : values.pop();
}

// 进行逻辑操作
bool performOperation(bool left, bool right, char op) {
    switch (op) {
        case '&': return left && right;
        case '|': return left || right;
        default: return false;
    }
}

// 将字符转换为布尔值
bool parseValue(char c) {
    return c == 'V';
}

// 返回运算符的优先级
int precedence(char op) {
    if (op == '!') return 3;
    if (op == '&') return 2;
    if (op == '|') return 1;
    return 0;
}








