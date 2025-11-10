#include <iostream>
#include <vector>
#include <queue>
#include <climits>

using namespace std;

//定义pair类型，用于存储边的信息
typedef pair<int, int> pii;

/// @brief 使用Dijkstra算法求解最短路径
/// @param start 
/// @param n 
/// @param graph 
/// @return 路径列表
vector<int> dijkstra(int start, int n, const vector<vector<pii>>& graph) {
    vector<int> dist(n + 1, INT_MAX);//初始化距离数组
    priority_queue<pii, vector<pii>, greater<pii>> pq;//使用优先队列进行优化
    dist[start] = 0; //起点到起点的距离为0
    pq.push({0, start}); //将起点加入优先队列

    while (!pq.empty()) { //当优先队列非空时
        int u = pq.top().second;
        int d = pq.top().first;
        pq.pop();

        if (d > dist[u]) continue;

        for (const auto& edge : graph[u]) {//遍历u的邻接点
            int v = edge.first;
            int weight = edge.second;
            if (dist[u] + weight < dist[v]) {//如果经过u到v的距离更短
                dist[v] = dist[u] + weight;
                pq.push({dist[v], v});//更新v的距离并加入优先队列
            }
        }
    }

    return dist;
}

int main() {
    int N, M;
    cin >> N >> M;
    //构建无向加权图
    vector<vector<pii>> graph(N + 1);
    for (int i = 0; i < M; ++i) {
        int x, y, w;
        cin >> x >> y >> w;
        graph[x].push_back({y, w});
        graph[y].push_back({x, w});
    }

    int H, R;
    cin >> H >> R;

    vector<int> grassPoints(H);
    for (int i = 0; i < H; ++i) {
        cin >> grassPoints[i];
    }
    //构建马匹和草场的邻接点
    vector<pii> horses(R);
    for (int i = 0; i < R; ++i) {
        cin >> horses[i].first >> horses[i].second;
    }
    //求解每只马匹从草场到每块草地的最短距离
    vector<vector<int>> distFromStart(R);
    vector<vector<int>> distToEnd(R);

    for (int i = 0; i < R; ++i) {
        distFromStart[i] = dijkstra(horses[i].first, N, graph);
        distToEnd[i] = dijkstra(horses[i].second, N, graph);
    }
    //求解每只马匹从草场到每块草地的最短距离的最小值
    for (int i = 0; i < R; ++i) {
        int minDistance = INT_MAX;
        for (int grassPoint : grassPoints) {//遍历草地更新最小值
            if (distFromStart[i][grassPoint] != INT_MAX && distToEnd[i][grassPoint] != INT_MAX) {
                minDistance = min(minDistance, distFromStart[i][grassPoint] + distToEnd[i][grassPoint]);
            }
        }
        cout << minDistance << endl;
    }

    return 0;
}