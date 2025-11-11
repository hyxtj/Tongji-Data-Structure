#include <iostream>
#include <string>

using namespace std;

// 定义队列支持的最大大小
const int MAX_SIZE = 10000;

// 定义一个支持获取最大值的队列类
class MaxQueue {
private:
    int data[MAX_SIZE];// 数组存储实际队列元素
    int maxData[MAX_SIZE];// 用于维护最大值索引的辅助数组
    int front, rear;    // 队列的头和尾指针
    int maxFront, maxRear;  //最大值队列的头和尾指针
    int size, maxSize;// 队列的当前大小和最大值队列的当前大小
    int capacity;  // 队列的容量
public:
    /*
        基本操作
    */
    // 构造函数，初始化队列并设置最大容量
    MaxQueue(int n) : front(0), rear(0), maxFront(0), maxRear(0), size(0), maxSize(0), capacity(n) {}
    // 检查队列是否为空
    bool isEmpty() { return size == 0;}
    // 检查队列是否已满
    bool isFull() {return size == capacity;}

    // 入队操作
void enqueue(int value) {
    if (isFull()) {
        cout << "Queue is Full" << endl;
        return;
    }

    // 维护辅助最大值队列，移除所有小于新元素的
    while (maxSize > 0 && data[maxData[(maxRear - 1 + MAX_SIZE) % MAX_SIZE]] < value) {
        // 从队列尾部移除较小的元素
        maxRear = (maxRear - 1 + MAX_SIZE) % MAX_SIZE;
        maxSize--;
    }

    // 添加新元素的索引到最大值辅助队列
    maxData[maxRear] = rear;
    maxRear = (maxRear + 1) % MAX_SIZE;
    maxSize++;

    // 将新元素添加到实际队列中
    data[rear] = value;
    rear = (rear + 1) % capacity;
    size++;
}

    // 出队操作
void dequeue() {
    if (isEmpty()) {
        cout << "Queue is Empty" << endl;
        return;
    }

    // 如果出队元素是最大元素，也需要移出最大值辅助队列
    if (maxSize > 0 && maxData[maxFront] == front) {
        maxFront = (maxFront + 1) % MAX_SIZE;
        maxSize--;
    }

    // 输出出队元素
    cout << data[front] << endl;
    // 更新队列头指针
    front = (front + 1) % capacity;
    size--;
}

// 获取当前队列的最大值
void getMax() {
    if (isEmpty()) {
        cout << "Queue is Empty" << endl;
        return;
    }

    // 最大元素位于最大值辅助队列的头部位置所对应的值
    cout << data[maxData[maxFront]] << endl;
}

    // 输出队列中所有元素并退出程序
    void quit() {
        for (int i = 0; i < size; i++) {
            int index = (front + i) % capacity;
            cout << data[index] << " ";
        }
        cout << endl;
    }
};

// 主程序逻辑
int main() {
    int n;
    // 读取队列的容量
    cin >> n;
    MaxQueue mq(n);

    string command;
    // 处理用户的命令输入
    while (cin >> command) {
        if (command == "enqueue") {
            int value;
            cin >> value;
            mq.enqueue(value);
        } else if (command == "dequeue") {
            mq.dequeue();
        } else if (command == "max") {
            mq.getMax();
        } else if (command == "quit") {
            mq.quit();
            // 退出程序循环
            break;
        }
    }

    return 0;
}