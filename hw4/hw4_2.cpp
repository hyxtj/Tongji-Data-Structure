#include <iostream>
#include <vector>
#include <queue>
#include <iomanip>

using namespace std;

/// @brief 广度优先搜索计算每个节点之间的距离
/// @param start 
/// @param adj 
/// @param distances 
/// @return 无
void bfs(int start, vector<vector<int>>& adj, vector<int>& distances) {
    queue<int> q;//创建一个队列
    q.push(start); //将起始节点加入队列
    distances[start] = 0; //起始节点的距离为0
    while (!q.empty()) {///当队列不为空时
        int u = q.front();///取出队首元素
        q.pop();///将队首元素出队
        for (int v : adj[u]) {///遍历与队首元素相邻的节点
            if (distances[v] == -1) {///如果该节点的距离未知
                distances[v] = distances[u] + 1;///该节点的距离为当前节点的距离+1
                q.push(v);///将该节点加入队列
            }
        }
    }
}

//时间复杂度
int main() {
    int N, M;
    cin >> N >> M;

    vector<vector<int>> adj(N + 1);
    for (int i = 0; i < M; ++i) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }


    // 遍历每个节点，计算每个节点到其他节点的距离，并统计距离<=6的节点数量
    for (int i = 1; i <= N; ++i) {
        vector<int> distances(N + 1, -1);//初始化距离数组
        bfs(i, adj, distances);//计算i到其他节点的距离

        int count = 0; //统计距离<=6的节点数量
        for (int j = 1; j <= N; ++j) {
            if (distances[j] != -1 && distances[j] <= 6) {
                count++;
            }
        }
        // 输出每个节点的距离<=6的节点数量占总节点数量的百分比
        float percentage = (float)count / N * 100;
        cout << i << ": " << fixed << setprecision(2) << percentage << "%" << endl;
    }

    return 0;
}