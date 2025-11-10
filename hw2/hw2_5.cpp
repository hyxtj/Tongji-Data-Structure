#include <iostream>
#include <string>

using namespace std;

const int MAX_SIZE = 10000;

class MaxQueue {
private:
    int data[MAX_SIZE];
    int maxData[MAX_SIZE];
    int front, rear;
    int maxFront, maxRear;
    int size, maxSize;
    int capacity;

public:
    MaxQueue(int n) : front(0), rear(0), maxFront(0), maxRear(0), size(0), maxSize(0), capacity(n) {}

    bool isEmpty() {
        return size == 0;
    }

    bool isFull() {
        return size == capacity;
    }

    void enqueue(int value) {
        if (isFull()) {
            cout << "Queue is Full" << endl;
            return;
        }

        // 维护最大值的双端队列, 移除所有小于新元素的
        while (maxSize > 0 && data[maxData[(maxRear - 1 + MAX_SIZE) % MAX_SIZE]] < value) {
            maxRear = (maxRear - 1 + MAX_SIZE) % MAX_SIZE;
            maxSize--;
        }

        // 在maxData中添加新元素的索引位置
        maxData[maxRear] = rear;
        maxRear = (maxRear + 1) % MAX_SIZE;
        maxSize++;

        // 入队操作
        data[rear] = value;
        rear = (rear + 1) % capacity;
        size++;
    }

    void dequeue() {
        if (isEmpty()) {
            cout << "Queue is Empty" << endl;
            return;
        }

        // 如果出队元素是最大元素，需要同步更新maxData队列
        if (maxSize > 0 && maxData[maxFront] == front) {
            maxFront = (maxFront + 1) % MAX_SIZE;
            maxSize--;
        }

        cout << data[front] << endl;
        front = (front + 1) % capacity;
        size--;
    }

    void getMax() {
        if (isEmpty()) {
            cout << "Queue is Empty" << endl;
            return;
        }

        // 最大元素是maxData队列的头部位置存储的元素
        cout << data[maxData[maxFront]] << endl;
    }

    void quit() {
        for (int i = 0; i < size; i++) {
            int index = (front + i) % capacity;
            cout << data[index] << " ";
        }
        cout << endl;
    }
};

int main() {
    int n;
    cin >> n;
    MaxQueue mq(n);

    string command;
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
            break;
        }
    }

    return 0;
}