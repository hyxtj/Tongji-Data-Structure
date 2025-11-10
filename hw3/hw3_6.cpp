
///
//  解释以下代码
//  1. 代码功能：给定二叉树的前序遍历和中序遍历，输出后序遍历
//  2. 代码思路：递归地构建二叉树，然后进行后序遍历
//  3. 代码解释：
//     1. buildPostOrder函数：递归构建二叉树，然后进行后序遍历
//     2. buildPostOrder参数：
//        1. preorder：前序遍历
//        2. inorder：中序遍历
//        3. postorder：后序遍历
//        4. preorderStart：前序遍历的起始位置
//        5. inorderStart：中序遍历的起始位置
//        6. inorderEnd：中序遍历的结束位置
//        7. inorderMap：中序遍历的字符映射
//     3. buildPostOrder返回值：是否构建成功
//     4. main函数：
//        1. 读取输入的前序遍历和中序遍历
//        2. 递归构建二叉树，然后进行后序遍历
//        3. 输出后序遍历
//  4. 复杂度分析：
//     1. 时间复杂度：O(n)
//     2. 空间复杂度：O(n)
///


#include <iostream>
#include <string>
#include <unordered_map>

using namespace std;

// 递归构建二叉树，然后进行后序遍历
// preorderStart：前序遍历的起始位置
// inorderStart：中序遍历的起始位置
// inorderEnd：中序遍历的结束位置
// inorderMap：中序遍历的字符映射
// 返回值：是否构建成功
bool buildPostOrder(const string& preorder, const string& inorder, string& postorder, 
                    int preorderStart, int inorderStart, int inorderEnd, unordered_map<char, int>& inorderMap) {
    if (inorderStart > inorderEnd) {
        return true;// 递归结束条件
    }
    
    char root = preorder[preorderStart];// 根节点
    int inorderIndex = inorderMap.count(root) > 0 ? inorderMap[root] : -1;// 根节点在中序遍历的位置
    
    
    // 如果根节点不在中序遍历中，返回错误
    if (inorderIndex == -1) {
        return false;
    }
    
    // 递归构建左右子树
    bool leftSuccess = buildPostOrder(preorder, inorder, postorder, 
                                      preorderStart + 1, inorderStart, inorderIndex - 1, inorderMap);
    if (!leftSuccess) return false;

    bool rightSuccess = buildPostOrder(preorder, inorder, postorder, 
                                       preorderStart + (inorderIndex - inorderStart) + 1, inorderIndex + 1, inorderEnd, inorderMap);
    if (!rightSuccess) return false;

    // 后序遍历
    postorder += root;
    return true;
}

int main() {
    string line;
    while (getline(cin, line)) {
        if (line.empty()) {
            continue;
        }

        size_t spacePos = line.find(' ');
        string preorder = line.substr(0, spacePos);
        string inorder = line.substr(spacePos + 1);

        string postorder;
        unordered_map<char, int> inorderMap;
        for (int i = 0; i < inorder.size(); ++i) {
            inorderMap[inorder[i]] = i;
        }

        bool success = buildPostOrder(preorder, inorder, postorder, 0, 0, inorder.size() - 1, inorderMap);
        
        if (success) {
            cout << postorder << endl;
        } else {
            cout << "Error" << endl;
        }
    }

    return 0;
}