#include <iostream>
#include <cstring>
using namespace std;

// 返回状态码用于表示操作结果
typedef int Status;
#define QUEUE_OVERFLOW -2
#define ERROR -1
#define OK 0

// 存储坐标的结构体
struct Position {
    int x;
    int y;
};

// 链表节点的定义
struct QueueNode {
    Position data;
    QueueNode* next;
};

// 链式队列的定义
struct LinkedQueue {
    QueueNode* front;
    QueueNode* rear;
};

// 队列操作函数声明
void initQueue(LinkedQueue& q);
void destroyQueue(LinkedQueue& q);
Status enqueue(LinkedQueue& q, Position e);
Status dequeue(LinkedQueue& q, Position& e);
bool isEmpty(LinkedQueue& q);

// 初始化队列
void initQueue(LinkedQueue& q) {
    q.front = q.rear = new(nothrow) QueueNode;
    if (!q.front)
        exit(QUEUE_OVERFLOW);
    q.front->next = nullptr;
}

// 销毁队列
void destroyQueue(LinkedQueue& q) {
    while (q.front) {
        q.rear = q.front->next;
        delete q.front;
        q.front = q.rear;
    }
}

// 入队操作
Status enqueue(LinkedQueue& q, Position e) {
    QueueNode* newNode = new(nothrow) QueueNode;
    if (!newNode)
        exit(QUEUE_OVERFLOW);
    newNode->data = e;
    newNode->next = nullptr;
    q.rear->next = newNode;
    q.rear = newNode;
    return OK;
}

// 出队操作
Status dequeue(LinkedQueue& q, Position& e) {
    if (q.front == q.rear)
        return ERROR;
    QueueNode* temp = q.front->next;
    e = temp->data;
    q.front->next = temp->next;
    if (q.rear == temp)
        q.rear = q.front;
    delete temp;
    return OK;
}

// 判断队列是否为空
bool isEmpty(LinkedQueue& q) {
    return q.rear == q.front;
}

// 宽度优先搜索（BFS）算法用于标记连通区域
void bfs(int rows, int cols, bool grid[1010][1010], bool visited[1010][1010], int startX, int startY) {
    LinkedQueue queue;
    initQueue(queue);
    Position start = { startX, startY }, current;
    enqueue(queue, start);
    visited[startX][startY] = true;
    const int directions[4][2] = { {0, -1}, {0, 1}, {-1, 0}, {1, 0} };

    while (!isEmpty(queue)) {
        dequeue(queue, current);
        for (auto& dir : directions) {
            int newX = current.x + dir[0];
            int newY = current.y + dir[1];
            if (newX < 0 || newX >= rows || newY < 0 || newY >= cols || visited[newX][newY] || !grid[newX][newY])
                continue;
            Position newPos = { newX, newY };
            visited[newX][newY] = true;
            enqueue(queue, newPos);
        }
    }
    destroyQueue(queue);
}

bool grid[1010][1010];
bool visited[1010][1010];
int main() {
    memset(visited, false, sizeof(visited));
    int n, m, islandCount = 0;

    cin >> n >> m;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            cin >> grid[i][j];

    for (int i = 1; i < n - 1; i++)
        for (int j = 1; j < m - 1; j++) {
            if (!grid[i][j] || visited[i][j]) 
                continue;
            islandCount++;
            bfs(n, m, grid, visited, i, j);
        }

    cout << islandCount << endl;
    return 0;
}