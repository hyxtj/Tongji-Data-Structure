#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXN 10100

typedef struct TreeNode {
    char label;// 标签
    int left;// 左孩子索引
    int right;// 右孩子索引
} TreeNode;

TreeNode tree1[MAXN];
TreeNode tree2[MAXN];
int treeDepth1 = 0;
int treeDepth2 = 0;

/**
 * @brief    构建树       
 * @param   tree[]   树数组
 * @param   n        树的节点数
 * @return  rootTndex 树的高度  
 */
int buildTree(TreeNode tree[], int n) {
    int *root = (int*)calloc(n, sizeof(int)); // 用于判断根节点
    if (!root) {
        printf("Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < n; i++) {
        char left[10], right[10];
        scanf(" %c %s %s", &tree[i].label, left, right);
        tree[i].left = (left[0] == '-') ? -1 : atoi(left);// 转换字符串为整数
        tree[i].right = (right[0] == '-') ? -1 : atoi(right); // 转换字符串为整数
        if (tree[i].left != -1) root[tree[i].left] = 1; // 标记左孩子
        if (tree[i].right != -1) root[tree[i].right] = 1;// 标记右孩子
    }

    int rootIndex = -1;
    for (int i = 0; i < n; i++) 
        if (root[i] == 0) {
            rootIndex = i;
            break;
        }// 找到根节点，计算根节点索引

    free(root);
    return rootIndex;
}

int isomorphic(int r1, int r2, TreeNode tree1[], TreeNode tree2[]);

int calculateDepth(int root, TreeNode tree[], int depth);

int main() {
    int n1, n2;
    
    scanf("%d", &n1);
    int root1 = buildTree(tree1, n1);
    
    scanf("%d", &n2);
    int root2 = buildTree(tree2, n2);
    
    if (n1 != n2 || ((n1 == 0) != (n2 == 0))) {
        printf("No\n");
    } else {
        int result = isomorphic(root1, root2, tree1, tree2);
        printf("%s\n", result ? "Yes" : "No");
    }

    treeDepth1 = calculateDepth(root1, tree1, 0);
    treeDepth2 = calculateDepth(root2, tree2, 0);

    printf("%d\n", treeDepth1);
    printf("%d\n", treeDepth2);

    return 0;
}

// 判断是否是同构
int isomorphic(int r1, int r2, TreeNode tree1[], TreeNode tree2[]) {
    if (r1 == -1 && r2 == -1) return 1; // 两个树都为空

    if ((r1 == -1) != (r2 == -1)) return 0; // 一个为空一个不为空，不同构

    if (tree1[r1].label != tree2[r2].label) return 0; // 顶点的值不同，不同构

    // 默认不交换孩子来递归
    int noSwapLeft = isomorphic(tree1[r1].left, tree2[r2].left, tree1, tree2);
    int noSwapRight = isomorphic(tree1[r1].right, tree2[r2].right, tree1, tree2);

    // 交换孩子来递归
    int swapLeft = isomorphic(tree1[r1].left, tree2[r2].right, tree1, tree2);
    int swapRight = isomorphic(tree1[r1].right, tree2[r2].left, tree1, tree2);

    return (noSwapLeft && noSwapRight) || (swapLeft && swapRight);
}

// 计算树深度
int calculateDepth(int root, TreeNode tree[], int depth) {
    if (root == -1) return depth; // 空树深度为0
    int leftDepth = calculateDepth(tree[root].left, tree, depth + 1);// 计算左子树深度
    int rightDepth = calculateDepth(tree[root].right, tree, depth + 1);// 计算右子树深度
    return (leftDepth > rightDepth) ? leftDepth : rightDepth;// 返回左右子树深度的最大值
}