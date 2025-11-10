#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

struct Element {
    int sum;
    vector<int> indices;
    Element(int s, vector<int> idx) : sum(s), indices(idx) {}
};

struct Compare {
    bool operator()(const Element& a, const Element& b) {
        return a.sum > b.sum;
    }
};

vector<int> findSmallestSums(vector<vector<int>>& sequences, int m, int n) {
    priority_queue<Element, vector<Element>, Compare> pq;
    vector<int> result;
    
    // 初始化：将每个序列的第一个元素放入优先队列
    int initial_sum = 0;
    vector<int> initial_indices(m, 0);
    for (int i = 0; i < m; ++i) {
        initial_sum += sequences[i][0];
    }
    pq.push(Element(initial_sum, initial_indices));
    
    // 逐步构建最小和
    while (result.size() < n) {
        Element top = pq.top();
        pq.pop();
        result.push_back(top.sum);
        
        // 将下一个可能的和加入优先队列
        for (int i = 0; i < m; ++i) {
            if (top.indices[i] + 1 < n) {
                vector<int> new_indices = top.indices;
                new_indices[i]++;
                int new_sum = top.sum - sequences[i][top.indices[i]] + sequences[i][new_indices[i]];
                pq.push(Element(new_sum, new_indices));
            }
        }
    }
    
    return result;
}

int main() {
    int T;
    cin >> T;
    
    while (T--) {
        int m, n;
        cin >> m >> n;
        
        vector<vector<int>> sequences(m, vector<int>(n));
        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < n; ++j) {
                cin >> sequences[i][j];
            }
        }
        
        vector<int> result = findSmallestSums(sequences, m, n);
        
        for (int i = 0; i < n; ++i) {
            cout << result[i];
            if (i < n - 1) {
                cout << " ";
            }
        }
        cout << endl;
    }
    
    return 0;
}