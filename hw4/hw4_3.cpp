#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

/// @brief 边的结构体，包含两个端点和权重，重载了<运算符，方便排序
struct Edge {
    int u,// 边的起点
        v,  // 边的终点
        weight;//边的权重
    bool operator<(const Edge& other) const {
        return weight < other.weight;
    }
};

/// @brief 并查集类，实现了路径压缩和按秩合并
/// @note 路径压缩：将每个节点的父节点指向其根节点，使得路径长度变短
/// @note 按秩合并：将两个节点的根节点指向较小的节点，使得树的高度变小
/// @note 时间复杂度：O(nlogn)
/// @note 空间复杂度：O(n)  
class UnionFind {
public:
// 构造函数，初始化parent数组和rank数组
    UnionFind(int n) : parent(n), rank(n, 0) {
        for (int i = 0; i < n; ++i) 
            parent[i] = i;
    }
    int find(int x); // 查找根节点
    void unite(int x, int y); // 合并两个节点
    bool connected(int x, int y); // 判断两个节点是否连通

private:
    vector<int> parent;// 父节点数组
    vector<int> rank; // 秩数组
};

/// @brief 查找x的根节点
/// @param x 
/// @return x的根节点
int UnionFind::find(int x) {
    if (parent[x] != x) {
        parent[x] = find(parent[x]);
    }
    return parent[x];
}

/// @brief 合并两个节点
/// @param x 
/// @param y 
/// @return 无
void UnionFind::unite(int x, int y) {
    int rootX = find(x);// 查找x的根节点
    int rootY = find(y);//  查找y的根节点
    if (rootX != rootY) { // 若根节点不同，则合并
        if (rank[rootX] < rank[rootY]) {//若rootX的秩小于rootY的秩，则将rootX的双亲节点指向rootY
            parent[rootX] = rootY;// 合并rootX和rootY
        } else if (rank[rootX] > rank[rootY]) {// 若rootX的秩大于rootY的秩，则将rootY的双亲节点指向rootX
            parent[rootY] = rootX;
        } else {// 若rootX的秩等于rootY的秩，则将rootY的双亲节点指向rootX，并将rootX的秩+1
            parent[rootY] = rootX;
            rank[rootX]++;
        }
    }
}
/// @brief 判断两个节点是否连通
/// @note 若两个节点的根节点相同，则说明它们连通
/// @param x 
/// @param y 
/// @return 是否连通
bool UnionFind::connected(int x, int y) {
    return find(x) == find(y);
}
int main() {
    int n;
    cin >> n;

    vector<vector<int>> dist(n, vector<int>(n));
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            cin >> dist[i][j];
        }
    }

    int m;
    cin >> m;


    //求解过程
    vector<Edge> edges;// 边数组
    UnionFind uf(n);// 并查集
    
    for (int i = 0; i < m; ++i) {
        int a, b;
        cin >> a >> b;
        uf.unite(a - 1, b - 1); // 合并节点
    }

    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            // 边的权重为距离矩阵的元素
            edges.push_back({i, j, dist[i][j]});
        }
    }
    // 按权重排序
    sort(edges.begin(), edges.end());

    // 基于Kruskal算法求解最小生成树
    int totalCost = 0;
    for (const auto& edge : edges) {
        if (!uf.connected(edge.u, edge.v)) {
            uf.unite(edge.u, edge.v);
            totalCost += edge.weight;
        }
    }
    // 输出最小生成树的总权重
    cout << totalCost << endl;

    return 0;
}