#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

const int MAXN = 105;

int n;
int time_class[MAXN]; // 每门课程的学时
int indegree[MAXN]; // 每门课程的入度
vector<int> graph[MAXN]; // 课程依赖图
vector<int> revGraph[MAXN]; // 逆向课程依赖图
int earliestCompletion[MAXN]; // 每门课程的最早完成时间
bool onCriticalPath[MAXN]; // 课程是否在关键路径上
int maxCompletionTime = 0; // 全部课程的最短完成时间


/// @brief 拓扑排序
/// @details 先将所有课程的入度初始化为 0，然后将入度为 0 的课程入队，并将其最早完成时间设置为学时。
/// 然后依次弹出队首的课程，将其后继课程的入度减一，并更新其最早完成时间。若入度为 0，则将其入队。
/// 直到队列为空。最后，找到所有课程的最早完成时间，并找到关键路径上的课程。
void topoSort() { // 拓扑排序
    queue<int> q; // 队列
    for (int i = 1; i <= n; i++) {
        if (indegree[i] == 0) {
            q.push(i);  
            earliestCompletion[i] = time_class[i];// 最早完成时间为学时
        }
    }

    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (int v : graph[u]) {// 遍历课程 u 的后继课程
            indegree[v]--;  // 课程 v 的入度减一
            // 更新课程 v 的最早完成时间
            earliestCompletion[v] = max(earliestCompletion[v], earliestCompletion[u] + time_class[v]);
            if (indegree[v] == 0) {
                q.push(v);// 入度为零时入队
            }
        }
    }
    // 找到最短完成时间
    maxCompletionTime = *max_element(earliestCompletion + 1, earliestCompletion + n + 1);
}


/// @brief 找到关键路径上的课程
/// @details 从最早完成时间为 maxCompletionTime 的课程开始，逆向推导其前置课程，若其最早完成时间等于其前置课程的最早完成时间加上课程的学时，则课程在关键路径上。
/// 遍历所有课程，将其最早完成时间为 maxCompletionTime 的课程入队，并将其标记为在关键路径上。
/// 然后依次弹出队首的课程，将其前置课程的最早完成时间更新为其最早完成时间加上课程的学时，并将其标记为在关键路径上。
/// 直到队列为空。
void findCriticalPath() {
    // 从最早完成时间为 maxCompletionTime 的课程逆向推
    queue<int> q;
    for (int i = 1; i <= n; i++) {// 找到最早完成时间为 maxCompletionTime 的课程
        if (earliestCompletion[i] == maxCompletionTime) {
            q.push(i);
            onCriticalPath[i] = true;
        }
    }

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        for (int v : revGraph[u]) {// 遍历课程 u 的前置课程
            //若课程 u 的最早完成时间等于课程 v 的最早完成时间加上课程 u 的学时，则课程 v 也在关键路径上
            if (earliestCompletion[u] == earliestCompletion[v] + time_class[u]) {
                onCriticalPath[v] = true;
                q.push(v);
            }
        }
    }
}

int main() {
    cin >> n;

    for (int i = 1; i <= n; i++) {
        cin >> time_class[i];
        int c;
        cin >> c;
        for (int j = 0; j < c; j++) {
            int pre;
            cin >> pre;
            graph[pre].push_back(i); // 前置课程 -> 课程
            revGraph[i].push_back(pre); // 课程 -> 前置课程
            indegree[i]++;
        }
    }

    // 拓扑排序并计算最早完成时间
    topoSort();

    // 找到关键路径上的课程
    findCriticalPath();

    // 输出结果
    for (int i = 1; i <= n; i++) {
        cout << earliestCompletion[i] << ' ' << onCriticalPath[i] << endl;
    }

    return 0;
}