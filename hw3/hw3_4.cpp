#include <iostream>
#include <vector>
#include <string>
#include <stack>
#include <algorithm>

using namespace std;

// 树节点结构体
struct TreeNode {
    vector<TreeNode*> children;  // 保存子节点的指针列表
};
struct binaryTreeNode
{
    binaryTreeNode* left;
    binaryTreeNode* right;
};

// 计算二叉树的深度
int calculateBinaryTreeDepth(binaryTreeNode* root) {
    if (!root) return 0;
    // 递归计算左右子树的深度，取最大值加1
    return max(calculateBinaryTreeDepth(root->left), calculateBinaryTreeDepth(root->right)) + 1;
}


//树转换成二叉树
binaryTreeNode* convertToBinaryTree(TreeNode* node) {
    if (!node) return nullptr;
    binaryTreeNode* root = new binaryTreeNode();
    if (node->children.size() > 0) {
        // 将第一个孩子作为左孩子
        root->left = convertToBinaryTree(node->children[0]);
    }
    binaryTreeNode* current = root->left;
    for (int i = 1; i < node->children.size(); i++) {
        // 将其他孩子作为右孩子
        current->right = convertToBinaryTree(node->children[i]);
        current = current->right;
    }
    return root;
}

//递归释放内存
void deleteTree(TreeNode* node) {
    if (!node) return;
    for (TreeNode* child : node->children) {
        deleteTree(child);
    }
    delete node;
}
// 释放二叉树
void deleteBinaryTree(binaryTreeNode* root) {
    if (!root) return;
    deleteBinaryTree(root->left);
    deleteBinaryTree(root->right);
    delete root;
}



// 计算树的深度的递归函数
int calculateDepth(TreeNode* node)
 {
    if (!node) return 0;
    int maxDepth = 0;
    for (TreeNode* child : node->children) {// 遍历所有子节点, 递归计算子节点的深度
        maxDepth = max(maxDepth, calculateDepth(child));
    }
    return maxDepth + 1;  // 当前节点的深度加1
}


int main() {
    string input;
    int treeIndex = 1;
    while (getline(cin, input) && input[0] != '#') {
        stack<TreeNode*> nodeStack;  // 栈用于处理深度优先遍历
        TreeNode* root = new TreeNode();
        nodeStack.push(root);
        TreeNode* current = root;
        
        for (char dir : input) {
            if (dir == 'd') {
                // 向下，创建新节点并作为当前节点的孩子
                TreeNode* newNode = new TreeNode();
                current->children.push_back(newNode);
                nodeStack.push(newNode);
                current = newNode;
            } else if (dir == 'u') {
                // 向上，弹出当前节点，回到父节点
                nodeStack.pop();
                current = nodeStack.top();
            }
        }
        // 转换成二叉树
        binaryTreeNode* binaryRoot = convertToBinaryTree(root);
        // 计算深度

        int originalDepth = calculateDepth(root) - 1;
        int transformedDepth = calculateBinaryTreeDepth(binaryRoot) - 1;
        

        cout << "Tree " << treeIndex++ << ": " << originalDepth << " => " << transformedDepth << endl;
        deleteTree(root);
        deleteBinaryTree(binaryRoot);
    
    }

    return 0;
}


