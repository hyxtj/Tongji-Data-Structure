#include <iostream>
#include <map>
#include <set>

using namespace std;

// 定义二叉树节点结构
struct TreeNode {
    int val;
    int count; // 记录该值出现的次数
    TreeNode* left;
    TreeNode* right;
    TreeNode(int x) : val(x), count(1), left(nullptr), right(nullptr) {}
};

// 插入操作

/// @brief 对二叉树进行插入操作
/// @param root 
/// @param x 
void insert(TreeNode*& root, int x) {
    if (!root) {
        root = new TreeNode(x);
    } else if (x == root->val) {
        root->count++;
    } else if (x < root->val) {
        insert(root->left, x);// 递归左子树
    } else {
        insert(root->right, x);// 递归右子树
    }
}

// 删除操作

/// @brief 对二叉树进行删除操作
/// @param root 
/// @param x 
void remove(TreeNode*& root, int x) {
    if (!root) {
        cout << "None" << endl;
        return;
    }
    if (x == root->val) {
        if (root->count > 1) {
            root->count--; // 该值出现的次数大于1，只需要减1
        } else {
            if (!root->left) { 
                //如果左子树为空，则直接用右子树替换掉当前节点
                TreeNode* temp = root;
                root = root->right;
                delete temp;
            } else if (!root->right) {
                //如果右子树为空，则直接用左子树替换掉当前节点
                TreeNode* temp = root;
                root = root->left;
                delete temp;
            } else {
                //如果左右子树均不为空，则找到右子树中的最小值，替换掉当前节点的值和次数
                TreeNode* minNode = root->right;
                while (minNode->left) {
                    minNode = minNode->left;
                }
                root->val = minNode->val;
                root->count = minNode->count;
                //删除右子树中的最小值
                remove(root->right, minNode->val);
            }
        }
    } else if (x < root->val) {
        // 递归左子树
        remove(root->left, x);
    } else {
        // 递归右子树
        remove(root->right, x);
    }
}

// 查找操作


/// @brief 在二叉树中查找指定值的次数
/// @param root 
/// @param x 
/// @return 指定值出现的次数
int find(TreeNode* root, int x) {
    if (!root) {// 树为空
        return 0;
    }
    if (x == root->val) {
        return root->count; // 找到了，返回次数
    } else if (x < root->val) {// 递归左子树
        return find(root->left, x);
    } else {// 递归右子树
        return find(root->right, x);
    }
}

// 查找最小值

/// @brief 在二叉树中查找最小值
/// @param root 
/// @return 二叉树结点中的最小值
int findMin(TreeNode* root) {
    while (root->left) { // 找到最左边的节点
        root = root->left;
    }
    return root->val;// 返回最小值
}

// 查找前驱

/// @brief 在二叉树中查找指定值的前驱
/// @param root 
/// @param x 
/// @return 指定值的前驱或者-1
int findPredecessor(TreeNode* root, int x) {
    TreeNode* pred = nullptr;
    while (root) {
        if (x > root->val) {// x在右子树中，更新前驱
            pred = root;
            root = root->right;
        } else {// x在左子树中，更新根节点
            root = root->left;
        }
    }
    return pred ? pred->val : -1;// 返回前驱值或者-1
}

int main() {
    int n;
    cin >> n;
    
    TreeNode* root = nullptr;
    
    for (int i = 0; i < n; ++i) {
        int op, x;
        cin >> op;
        
        if (op == 1) {
            cin >> x;
            insert(root, x);
        } else if (op == 2) {
            cin >> x;
            remove(root, x);
        } else if (op == 3) {
            cin >> x;
            cout << find(root, x) << endl;
        } else if (op == 4) {
            cout << findMin(root) << endl;
        } else if (op == 5) {
            cin >> x;
            int pred = findPredecessor(root, x);
            if (pred == -1) {
                cout << "None" << endl;
            } else {
                cout << pred << endl;
            }
        }
    }
    
    return 0;
}