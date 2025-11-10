#include <iostream>
#include <string>
using namespace std;

// 简单整数栈的实现
class Stack {
private:
    int *data;     // 存放栈数据的数组
    int capacity;  // 栈的容量
    int top;       // 当前栈顶索引

public:
    Stack(int size)
    {
        capacity = size;
        data = new int[capacity];
        top = -1;  // 初始化栈顶
    }

    ~Stack() 
    {
        delete[] data;
    }

    bool isEmpty()
    {
        return top == -1;
    }

    void push(int value) 
    {
        if (top + 1 < capacity)
        {
            data[++top] = value;
        }
        else 
        {
            cerr << "Stack overflow"<<endl;
        }
    }

    void pop() 
    {
        if (!isEmpty()) 
        {
            --top;
        } else
        {
            cerr << "Stack underflow" << endl;
        }
    }

    int getTop() {
        if (!isEmpty()) 
            return data[top];
        
        return 0;
    }
};

pair<int, int> longestValidParentheses(const string &s) {
    int maxLength = 0;
    int startPos = 0;

    Stack stack(s.length() + 1); 
    stack.push(-1); 

    for (int i = 0; i < s.length(); ++i)
    {
        if (s[i] == '(') 
        {
            stack.push(i);
        } 
        else 
        {
            stack.pop();
            if (stack.isEmpty()) 
                stack.push(i);
            else
            {
                int length = i - stack.getTop();
                if (length > maxLength) 
                {
                    maxLength = length;
                    startPos = stack.getTop() + 1;
                }
            }
        }
    }

    return {maxLength, startPos};
}

int main() {
    string s;
    cin >> s;

    auto result = longestValidParentheses(s);
    cout << result.first << " " << result.second << endl;

    return 0;
}