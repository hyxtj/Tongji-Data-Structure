#include <iostream>
#include <vector>
#include <queue>
#include <unordered_map>

using namespace std;

/// @brief 使用拓扑排序算法，构造矩阵的邻接表
/// @param k 
/// @param conditions 
/// @return 矩阵的邻接表
vector<int> topologicalSort(int k, const vector<vector<int>>& conditions) {
    vector<int> inDegree(k + 1, 0); //记录每个节点的入度
    unordered_map<int, vector<int>> graph; //记录每个节点的邻接节点

    for (const auto& cond : conditions) { //遍历条件
        int above = cond[0], below = cond[1];
        graph[above].push_back(below);
        inDegree[below]++;
    }

    queue<int> q;//记录入度为0的节点
    for (int i = 1; i <= k; ++i) {
        if (inDegree[i] == 0) {
            q.push(i);
        }
    }

    vector<int> result; //记录拓扑排序的结果
    while (!q.empty()) { //拓扑排序过程
        int node = q.front();
        q.pop();
        result.push_back(node);
        for (int neighbor : graph[node]) {
            if (--inDegree[neighbor] == 0) {
                q.push(neighbor);
            }
        }
    }

    if (result.size() != k) { //有环则返回空表
        return {};
    }
    return result;
}

/// @brief 构造矩阵
/// @param k 
/// @param rowConditions 
/// @param colConditions 
/// @return 结果矩阵
vector<vector<int>> constructMatrix(int k, const vector<vector<int>>& rowConditions, const vector<vector<int>>& colConditions) {
    vector<int> rowOrder = topologicalSort(k, rowConditions);//拓扑排序
    vector<int> colOrder = topologicalSort(k, colConditions);

    if (rowOrder.empty() || colOrder.empty()) 
        return {};//有环则返回空表
    
    //构造矩阵
    vector<vector<int>> matrix(k, vector<int>(k, 0));
    unordered_map<int, int> rowIndex, colIndex;
    //记录每个节点在行和列中的索引
    for (int i = 0; i < k; ++i) {
        rowIndex[rowOrder[i]] = i;
        colIndex[colOrder[i]] = i;
    }

    for (int num = 1; num <= k; ++num) {
        matrix[rowIndex[num]][colIndex[num]] = num;//填充矩阵
    }

    return matrix;
}

int main() {
    int k, n, m;
    cin >> k >> n >> m;

    //定义行条件和列条件，初始化为0
    vector<vector<int>> rowConditions(n, vector<int>(2));
    vector<vector<int>> colConditions(m, vector<int>(2));

    for (int i = 0; i < n; ++i) {
        cin >> rowConditions[i][0] >> rowConditions[i][1];
    }

    for (int i = 0; i < m; ++i) {
        cin >> colConditions[i][0] >> colConditions[i][1];
    }
    //定义输出结果矩阵
    vector<vector<int>> result = constructMatrix(k, rowConditions, colConditions);


    if (result.empty()) {
        cout << -1 << endl;
    } else {
        for (const auto& row : result) {
            for (int num : row) {
                cout << num << " ";
            }
            cout << endl;
        }
    }

    return 0;
}