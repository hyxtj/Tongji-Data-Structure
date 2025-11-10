#define NINPUT //如果要使用输入输出重定向，请注释掉这行
#ifdef NINPUT
#include <iostream>
#include <vector>
#include <stack>

using namespace std;

const int N = 5; // 顶点数
void dfs(int v, vector<vector<int>>& map, vector<int>& path, vector<vector<int>>& all_paths, int& path_count) {
    if (path.size() == N * 2 - 1) { // 所有边都被访问过
        all_paths.push_back(path);// 找到一条欧拉路径
        path_count++; // 路径计数加1
        return;
    }

    for (int u = 0; u < N; ++u) {
        if (map[v][u] == 1) {
            map[v][u] = 0; // 标记这条边为已访问
            map[u][v] = 0; // 无向图，反向边也要标记
            path.push_back(u + 1); // 顶点编号从1开始
            dfs(u, map, path, all_paths, path_count);// 递归搜索下一个顶点
            path.pop_back(); // 回溯
            map[v][u] = 1; // 恢复这条边
            map[u][v] = 1; // 恢复反向边
        }
    }
}



int find_all_euler_paths(vector<vector<int>>& map, int start, vector<vector<int>>& all_paths) {
    vector<int> path;
    path.push_back(start); // 顶点编号从1开始
    int path_count = 0;
    dfs(start - 1, map, path, all_paths, path_count); // 顶点编号从1开始，但数组索引从0开始
    return path_count;
}

int main() {
    // 定义图的邻接矩阵
    vector<vector<int>> map = {
        {0, 1, 1, 0, 1},
        {1, 0, 1, 0, 1},
        {1, 1, 0, 1, 1},
        {0, 0, 1, 0, 1},
        {1, 1, 1, 1, 0}
    };

    // 从顶点1开始寻找所有欧拉路径
    int start_vertex = 1;
    vector<vector<int>> all_paths;
    int path_count = find_all_euler_paths(map, start_vertex, all_paths);

    // 输出所有路径
    cout << "Number of Euler paths: " << path_count << endl;
    for (const auto& path : all_paths) {
        for (int v : path) {
            cout << v << " ";
        }
        cout << endl;
    }
    return 0;
}
#endif

#ifndef NINPUT
#include <iostream>
#include <vector>
#include <stack>

using namespace std;

const int N = 5; // 顶点数

void dfs(int v, vector<vector<int>>& map, vector<int>& path, vector<vector<int>>& all_paths, int& path_count) {
    if (path.size() == N * 2 - 1) { // 所有边都被访问过
        all_paths.push_back(path);
        path_count++;
        return;
    }

    for (int u = 0; u < N; ++u) {
        if (map[v][u] == 1) {
            map[v][u] = 0; // 标记这条边为已访问
            map[u][v] = 0; // 无向图，反向边也要标记
            path.push_back(u + 1); // 顶点编号从1开始
            dfs(u, map, path, all_paths, path_count);
            path.pop_back(); // 回溯
            map[v][u] = 1; // 恢复这条边
            map[u][v] = 1; // 恢复反向边
        }
    }
}

int find_all_euler_paths(vector<vector<int>>& map, int start, vector<vector<int>>& all_paths) {
    vector<int> path;
    path.push_back(start); // 顶点编号从1开始
    int path_count = 0;
    dfs(start - 1, map, path, all_paths, path_count); // 顶点编号从1开始，但数组索引从0开始
    return path_count;
}

int main() {
    // 定义图的邻接矩阵
    vector<vector<int>> map(N, vector<int>(N));

    // 输入图的邻接矩阵
    cout << "Enter the adjacency matrix (5x5):" << endl;
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            cin >> map[i][j];
        }
    }

    // 从顶点1开始寻找所有欧拉路径
    int start_vertex = 1;
    vector<vector<int>> all_paths;
    int path_count = find_all_euler_paths(map, start_vertex, all_paths);

    // 输出所有路径
    cout << "Number of Euler paths: " << path_count << endl;
    for (const auto& path : all_paths) {
        for (int v : path) {
            cout << v << " ";
        }
        cout << endl;
    }

    return 0;
}
#endif