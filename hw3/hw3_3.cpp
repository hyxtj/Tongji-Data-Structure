#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <queue>
#include <vector>

using namespace std;

// 用于存储二叉树中每一个节点的左右子节点索引
struct TreeNode {
    int left;
    int right;
};

// 构建邻接表表示的图
void buildGraph(vector<vector<int>>& graph, TreeNode* nodes, int n) {
    for (int i = 0; i < n; i++) {
        if (nodes[i].left != -1) {// 如果左孩子存在，将左孩子加入邻接表
            graph[i].push_back(nodes[i].left);
            graph[nodes[i].left].push_back(i);
        }
        if (nodes[i].right != -1) {// 如果右孩子存在，将右孩子加入邻接表
            graph[i].push_back(nodes[i].right);
            graph[nodes[i].right].push_back(i);
        }
    }
}

// 计算从起点开始感染整棵树需要的时间
int calculateInfectionTime(vector<vector<int>>& graph, int start, int n) {
    vector<bool> visited(n, false);// 标记节点是否被访问
    queue<int> q;// 用于广度优先搜索
    q.push(start); // 将起点加入队列
    visited[start] = true;// 标记起点已被访问
    int time = -1; // 记录感染整棵树需要的时间
    while (!q.empty()) {
        int size = q.size();// 记录当前层节点个数
        // 每层前进一步
        time++;//更新时间
        for (int i = 0; i < size; i++) {
            int current = q.front();// 获取当前节点
            q.pop();// 弹出当前节点
            for (int neighbor : graph[current]) {
                if (!visited[neighbor]) {// 如果邻居节点未被访问，将其加入队列
                    visited[neighbor] = true;
                    q.push(neighbor);
                }
            }
        }
    }
    return time;
}

int main() {
    int n, start;
    scanf("%d %d", &n, &start);

    TreeNode* nodes = (TreeNode*)malloc(n * sizeof(TreeNode));
    for (int i = 0; i < n; i++) {
        scanf("%d %d", &nodes[i].left, &nodes[i].right);
    }

    vector<vector<int>> graph(n);
    buildGraph(graph, nodes, n);

    int result = calculateInfectionTime(graph, start, n);
    printf("%d\n", result);

    free(nodes);
    return 0;
}