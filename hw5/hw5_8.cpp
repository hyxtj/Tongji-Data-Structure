#include <iostream>
#include <unordered_map>
#include <vector>
#include <stack>

using namespace std;

class FreqStack {
public:
    FreqStack() : maxFreq(0) {}
    
    /// @brief 压入元素
    /// @param val 
    void push(int val) {
        freq[val]++;// 记录元素的频率
        int f = freq[val];
        if (f > maxFreq) {// 如果频率大于当前最大频率
            maxFreq = f;
        }
        group[f].push(val);// 压入元素到对应频率的栈中
    }
    
    /// @brief 弹出元素
    /// @return val 
    int pop() {
        // 从当前最大频率的栈中弹出元素
        int val = group[maxFreq].top();
        group[maxFreq].pop();
        freq[val]--;
        if (group[maxFreq].empty()) {
            maxFreq--;// 如果当前最大频率的栈为空，则降低最大频率
        }
        return val;
    }

private:
    unordered_map<int, int> freq; // 记录每个元素的频率
    unordered_map<int, stack<int>> group; // 记录每个频率对应的元素栈
    int maxFreq; // 记录当前最大频率
};

// // 以下为测试代码，提交时不需要包含
// int main() {
//     int n;
//     cin >> n;
//     FreqStack fs;
//     while (n--) {
//         string order;
//         cin >> order;
//         if (order == "push") {
//             int val;
//             cin >> val;
//             fs.push(val);
//         } else if (order == "pop") {
//             cout << fs.pop() << endl;
//         }
//     }
//     return 0;
// }