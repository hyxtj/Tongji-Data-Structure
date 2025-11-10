#include <iostream>
#include <vector>
#include <cstring>

using namespace std;

const int MAXN = 1001;  // 最大节点数
const int LOG = 10;    // log2(1000) ≈ 10

// 树的邻接表表示
vector<int> tree[MAXN];
// 记录每个节点的祖先
int parent[MAXN][LOG];
// 记录每个节点的深度
int depth[MAXN];
// 记录节点是否被访问过
bool visited[MAXN];


// 深度优先搜索，记录每个节点的深度和祖先
void dfs(int node, int par) {
    visited[node] = true;// 标记节点已被访问
    parent[node][0] = par;// 记录节点的父节点
    for (int i = 1; i < LOG; i++) {// 计算节点的祖先
        if (parent[node][i - 1] != -1) {
            parent[node][i] = parent[parent[node][i - 1]][i - 1];
        } else {
            parent[node][i] = -1;
        }
    }
    for (int child : tree[node]) {
        // 如果子节点未被访问，递归访问子节点
        if (child != par && !visited[child]) {
            depth[child] = depth[node] + 1;
            dfs(child, node);}
    }
}

// 查找两个节点的最近公共祖先

int lca(int u, int v) {
    if (depth[u] < depth[v]) {
        swap(u, v); // 假设u更深，则先将u和v交换，确保u更深
    }
    int diff = depth[u] - depth[v];// 计算深度差
    for (int i = 0; i < LOG; i++)// 将u移动到与v同一深度 
        if ((1 << i) & diff) 
            u = parent[u][i];
    if (u == v) return u;
    
    for (int i = LOG - 1; i >= 0; i--) // 同时向上移动u和v
        if (parent[u][i] != parent[v][i]) {
            u = parent[u][i];
            v = parent[v][i];
        }

    return parent[u][0];// 返回LCA
}

/// @brief  查找根节点
/// @param n 节点数
/// @return  根节点
int find_root(int n) {
    vector<bool> has_parent(n + 1, false);// 记录每个节点是否有父节点
    for (int i = 1; i <= n; i++) // 遍历所有节点，记录有父节点的节点
        for (int child : tree[i]) 
            has_parent[child] = true;
        
    
    for (int i = 1; i <= n; i++) // 找到没有父节点的节点，即根节点
        if (!has_parent[i]) return i;
        
    
    return 1;  // 默认返回1
}

int main() {
    int T;
    cin >> T;
    while (T--) {
        int N, M;
        cin >> N >> M;
        
        for (int i = 1; i <= N; i++) {
            tree[i].clear();
        }
        memset(parent, -1, sizeof(parent));
        memset(depth, 0, sizeof(depth));
        memset(visited, false, sizeof(visited));
        
        for (int i = 0; i < N - 1; i++) {
            int a, b;
            cin >> a >> b;
            tree[a].push_back(b);
            // 假设输入是有方向的，不需要双向连接
        }
        
        // 动态查找根节点
        int root = find_root(N);
        depth[root] = 0;
        dfs(root, -1);
        
        while (M--) {
            int x, y;
            cin >> x >> y;
            cout << lca(x, y) << endl;
        }
    }
    
    return 0;
}