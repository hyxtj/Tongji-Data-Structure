#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;
/// @brief 深度优先搜索
/// @param v 
/// @param adj 
/// @param visited 
/// @param component
/// @return 无
void dfs(int v, const vector<vector<int>>& adj, vector<bool>& visited, vector<int>& component) {
    visited[v] = true; //标记为已访问
    component.push_back(v); //加入当前连通分量
    for (int u : adj[v]) {//遍历邻接点
        if (!visited[u]) {//若未访问过，则递归访问
            dfs(u, adj, visited, component);
        }
    }
}

/// @brief 广度优先搜索
/// @param v 
/// @param adj 
/// @param visited 
/// @param component 
/// @return 无
void bfs(int v, const vector<vector<int>>& adj, vector<bool>& visited, vector<int>& component) {
    queue<int> q;//创建队列
    q.push(v); //将起始点加入队列
    visited[v] = true; //标记为已访问
    while (!q.empty()) { // 当队列不为空时
        int u = q.front(); //取出队首元素
        q.pop(); //队首元素出队
        component.push_back(u); //加入当前连通分量
        for (int w : adj[u]) {//遍历邻接点
            if (!visited[w]) {
                visited[w] = true;//标记为已访问
                q.push(w);//加入队列
            }
        }
    }
}

//时间复杂度：O(n+m)，n为顶点数，m为边数
//空间复杂度：O(n)，用于存储visited数组和component数组
int main() {
    int n, m;
    cin >> n >> m;
    //邻接矩阵的具体实现
    vector<vector<int>> adj(n);
    for (int i = 0; i < m; ++i) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    // Sort adjacency lists to ensure smallest vertex is visited first
    for (int i = 0; i < n; ++i) {
        sort(adj[i].begin(), adj[i].end());
    }

    vector<bool> visited(n, false);
    vector<vector<int>> dfs_components, bfs_components;

    // DFS
    for (int i = 0; i < n; ++i) {
        if (!visited[i]) {
            vector<int> component;
            dfs(i, adj, visited, component);
            dfs_components.push_back(component);
        }
    }

    // Reset visited array for BFS
    fill(visited.begin(), visited.end(), false);

    // BFS
    for (int i = 0; i < n; ++i) {
        if (!visited[i]) {
            vector<int> component;
            bfs(i, adj, visited, component);
            bfs_components.push_back(component);
        }
    }

    /*
        输出结果相应代码
    */
    // Output DFS result
    for (const auto& component : dfs_components) {
        cout << "{";
        for (int i = 0; i < component.size(); ++i) {
            cout << component[i];
            if (i < component.size() - 1) cout << " ";
        }
        cout << "}";
    }
    cout << endl;

    // Output BFS result
    for (const auto& component : bfs_components) {
        cout << "{";
        for (int i = 0; i < component.size(); ++i) {
            cout << component[i];
            if (i < component.size() - 1) cout << " ";
        }
        cout << "}";
    }
    cout << endl;

    return 0;
}