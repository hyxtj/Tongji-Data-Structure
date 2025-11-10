#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct TreeNode {
    char value;
    struct TreeNode* left;
    struct TreeNode* right;
} TreeNode;

typedef struct Stack {
    TreeNode* nodes[100];  // 假设最多不会超过100个节点（根据具体情况调整大小）
    int top;
} Stack;

void push(Stack* stack, TreeNode* node) {
    stack->nodes[++(stack->top)] = node;
}

TreeNode* pop(Stack* stack) {
    if (stack->top == -1) return NULL;
    return stack->nodes[(stack->top)--];
}

TreeNode* createNode(char value) {
    TreeNode* newNode = (TreeNode*)malloc(sizeof(TreeNode));
    if (!newNode) {
        printf("Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    newNode->value = value;
    newNode->left = newNode->right = NULL;
    return newNode;
}

// 根据操作序列构造二叉树
TreeNode* constructTree(char operations[][100], int n) {
    Stack stack;
    stack.top = -1;  // 手动初始化栈

    TreeNode* root = NULL;
    TreeNode* current = NULL;

    for (int i = 0; i < n; ++i) {
        if (strncmp(operations[i], "push", 4) == 0) {
            char nodeValue = operations[i][5]; // 读取节点值
            TreeNode* newNode = createNode(nodeValue);//创建新节点
            if (!root) {root = newNode;} // 如果根节点为空，将新节点作为根节点
            if (current) {
                if (!current->left) {current->left = newNode;} // 如果当前节点的左孩子为空，将新节点作为左孩子
                else {current->right = newNode;}//否则将新节点作为右孩子
            }
            push(&stack, newNode);//将新节点压入栈
            current = newNode; // 更新当前节点
        } else if (strncmp(operations[i], "pop", 3) == 0) {
            current = pop(&stack);//弹出栈顶元素
        }
    }
    return root;
}

void postorderTraversal(TreeNode* node) {
    if (!node) return;
    postorderTraversal(node->left);//递归左子树
    postorderTraversal(node->right);//递归右子树
    printf("%c", node->value);//输出根节点
}

void freeTree(TreeNode* node) {
    if (!node) return;
    freeTree(node->left);//递归释放左子树
    freeTree(node->right);//递归释放右子树
    free(node);//释放当前节点
}

int main() {
    int n;
    scanf("%d", &n);
    char operations[200][100];  // 使用固定大小的二维字符数组
    getchar(); // 读取并忽略掉换行符

    for (int i = 0; i < 2 * n; ++i) {
        fgets(operations[i], sizeof(operations[i]), stdin);
        operations[i][strcspn(operations[i], "\n")] = '\0'; // 去掉换行符
    }

    TreeNode* root = constructTree(operations, 2 * n);
    postorderTraversal(root);
    printf("\n");

    freeTree(root);
    return 0;
}