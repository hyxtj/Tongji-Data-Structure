// #include <stdio.h>
// #include <stdlib.h>

// // ����ڵ�ṹ�壬��ʾ˫��ѭ�������е�һ���ڵ�
// typedef struct Node 
// {
//     int data;                  // �����򣬴洢�ڵ��ֵ
//     struct Node* prior;        // ָ��ֱ��ǰ���ڵ��ָ��
//     struct Node* next;         // ָ��ֱ�Ӻ�̽ڵ��ָ��
// } Node, *CircularDoublyLinkedList;

// // ��ʾ�˵���������ʾ�û���������
// void displayMenu() 
// {
//     printf("*************************************************\n");
//     printf("*\tԼɪ��˫��������Ϸ��ʼ\t*\n");
//     printf("*\t�������ÿ͵ĸ����������뿪�ÿ͵ļ�����ͷ����뿪�ÿ͵ļ����\t\t\t*\n");
// }

// // ����˫��ѭ������
// void createCircularList(CircularDoublyLinkedList* head, int numPassengers) {
//     int i;
//     // ����ͷ�ڵ㲢��ʼ����ʹ��ָ������
//     *head = (Node*)malloc(sizeof(Node));
//     (*head)->data = 1; // ��һ���ڵ�����ݸ�ֵΪ1
//     (*head)->next = *head;
//     (*head)->prior = *head;

//     Node* current;
//     Node* tail = *head; // ��ʼ��β�ڵ�Ϊͷ�ڵ�
//     // ��������Ľڵ�
//     for (i = 0; i < numPassengers - 1; i++) {
//         current = (Node*)malloc(sizeof(Node)); // �����½ڵ�
//         current->data = i + 2; // ��ֵΪ��2��ʼ������

//         // �ҵ���ǰ���һ���ڵ㣬���½ڵ��������ĩβ
//         current->next = *head; // �½ڵ����һ���ڵ���ͷ�ڵ�
//         current->prior = tail; // �½ڵ��ǰһ���ڵ��ǵ�ǰ��β�ڵ�
//         tail->next = current; // ��ǰβ�ڵ����һ���ڵ����½ڵ�
//         (*head)->prior = current; // ͷ�ڵ��ǰһ���ڵ����½ڵ㣨�γ�ѭ����
//         tail = current; // ����β�ڵ�Ϊ�½ڵ�
//     }
// }

// // ���Լɪ�����⣬��ӡ�����ߺ����ߵ�λ��
// void solveJosephusProblem(CircularDoublyLinkedList list, int totalPassengers, int m, int k) {
//     Node* current = list; // ��ͷ�ڵ㿪ʼ
//     int eliminatedCount = 1; // ��¼�Ѿ�������������

//     printf("����λ��Ϊ��\n");
//     // �����������ÿ�С����������һ��ʱ������ѭ��
//     while (eliminatedCount <= totalPassengers / 2) {
//         Node* toRemove = current->next; // ����һ���ڵ㿪ʼ����
//         // ˳ʱ���ƶ�m�����ҵ���һ��Ҫɾ���Ľڵ�
//         for (int j = 1; j < m - 1; j++) {
//             current = current->next;
//             toRemove = current->next;
//         }
//         printf("%d ", toRemove->data); // ��ӡ���Ƴ��Ľڵ�����
//         current->next = toRemove->next; // �Ƴ��ڵ�
//         toRemove->next->prior = current;
//         free(toRemove); // �ͷ�ɾ���Ľڵ���ڴ�
//         current = current->next; // �ƶ�����һ���ڵ�
//         eliminatedCount++;

//         // ����Ƿ�ﵽ����������һ��
//         if (eliminatedCount > totalPassengers / 2) break;

//         Node* toRemoveReverse = current->prior; // ��ǰһ���ڵ㿪ʼ��ʱ�����
//         // ��ʱ���ƶ�k�����ҵ���һ��Ҫɾ���Ľڵ�
//         for (int j = 1; j < k - 1; j++) {
//             current = current->prior;
//             toRemoveReverse = current->prior;
//         }
//         printf("%d ", toRemoveReverse->data); // ��ӡ���Ƴ��Ľڵ�����
//         current->prior = toRemoveReverse->prior; // �Ƴ��ڵ�
//         toRemoveReverse->prior->next = current;
//         free(toRemoveReverse); // �ͷ�ɾ���Ľڵ���ڴ�
//         current = current->prior; // �ƶ���ǰһ���ڵ�
//         eliminatedCount++;
//     }

//     printf("\n����λ��Ϊ��\n");
//     // ������ߵ�λ�ã�����δ��ɾ���Ľڵ�
//     for (int j = 0; j < totalPassengers / 2; j++, current = current->next) {
//         printf("%d ", current->prior->data);
//     }
//     printf("\n");
// }

// int main() {
//     displayMenu(); // ��ʾ�˵�
//     int numPassengers = 0, m = 0, k = 0;
//     scanf("%d %d %d", &numPassengers, &m, &k); // ��ȡ�û�������ÿ������ͼ����

//     CircularDoublyLinkedList passengersList = NULL; // ��������ָ��
//     createCircularList(&passengersList, numPassengers); // ����ѭ������
    
//     solveJosephusProblem(passengersList, numPassengers, m, k); // ���Լɪ������

//     // �ͷ��������нڵ���ڴ�, �ӵ�һ���ڵ㿪ʼ
//     Node* current = passengersList->next;
//     while (current != passengersList) {
//         Node* next = current->next;
//         free(current);
//         current = next;
//     }
//     free(passengersList); // �ͷ�ͷ�ڵ�

//     return 0;
// }


// #include <iostream>
// #include <stdexcept> // 用于异常处理

// template<typename T>
// class Stack {
// private:
//     T* data;           // 数组指针，用于存储栈元素
//     int top;           // 当前栈顶的索引
//     int capacity;      // 栈的最大容量

// public:
//     // 构造函数
//     Stack(int maxSize) : capacity(maxSize), top(-1) {
//         data = new T[capacity]; // 动态分配数组空间
//     }

//     // 析构函数
//     ~Stack() {
//         delete[] data; // 释放分配的内存
//     }

//     // 入栈操作
//     void push(T element) {
//         if (isFull()) {
//             throw std::overflow_error("栈已满");
//         }
//         data[++top] = element;
//     }

//     // 出栈操作
//     T pop() {
//         if (isEmpty()) {
//             throw std::underflow_error("栈为空");
//         }
//         return data[top--];
//     }

//     // 查看栈顶元素
//     T peek() const {
//         if (isEmpty()) {
//             throw std::underflow_error("栈为空");
//         }
//         return data[top];
//     }

//     // 判断栈是否为空
//     bool isEmpty() const {
//         return top == -1;
//     }

//     // 判断栈是否已满
//     bool isFull() const {
//         return top == capacity - 1;
//     }

//     // 返回当前栈内元素数量
//     int size() const {
//         return top + 1;
//     }
// };

// // 主函数示例
// int main() {
//     try {
//         Stack<int> stack(5); // 创建一个最大容量为5的栈

//         stack.push(10);
//         stack.push(20);
//         stack.push(30);

//         std::cout << "栈顶元素: " << stack.peek() << std::endl; // 输出30

//         std::cout << "出栈: " << stack.pop() << std::endl;    // 输出30
//         std::cout << "出栈: " << stack.pop() << std::endl;    // 输出20

//         stack.push(40);
//         std::cout << "当前栈大小: " << stack.size() << std::endl; // 输出2

//         while (!stack.isEmpty()) {
//             std::cout << "出栈: " << stack.pop() << std::endl;
//         }
//     }
//     catch (const std::exception& e) {
//         std::cerr << "异常: " << e.what() << std::endl;
//     }

//     return 0;
// }



// #include <iostream>
// #include <stack>
// #include <string>

// using namespace std;

// bool isValidSequence(const string& inSeq, const string& outSeq) {
//     stack<char> station;
//     int inIndex = 0, outIndex = 0;
//     int n = inSeq.size();

//     while (outIndex < n) {
//         // 如果栈顶元素等于出站序列中的当前字符
//         while (!station.empty() && station.top() == outSeq[outIndex]) {
//             station.pop();
//             outIndex++;
//         }
//         // 如果入站序列还有元素可以加入栈
//         if (inIndex < n) {
//             station.push(inSeq[inIndex++]);
//         } else {
//             break;
//         }
//     }

//     // 清空栈中元素，并检查剩余出站序列
//     while (!station.empty() && station.top() == outSeq[outIndex]) {
//         station.pop();
//         outIndex++;
//     }

//     return station.empty() && outIndex == n;
// }

// int main() {
//     string inSeq;
//     // 读入入站序列
//     cin >> inSeq;

//     string outSeq;
//     // 逐行读取出站序列直至EOF
//     while (cin >> outSeq) {
//         if (isValidSequence(inSeq, outSeq)) {
//             cout << "yes" << endl;
//         } else {
//             cout << "no" << endl;
//         }
//     }

//     return 0;
// }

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