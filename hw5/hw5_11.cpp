#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>

using namespace std;

// 定义一个结构体表示家族中的成员
struct familyPerson {
    string name;        // 成员的名字
    string parent;      // 成员的父辈名字
    vector<string> children; // 成员的子辈名字列表
};

// 读取家族树结构并构建家族成员信息

/// @brief 读取家族树结构并构建家族成员信息
/// @param n 
/// @param family 
/// @param names 
/// @param depth 
void reFamilyTree(int n, unordered_map<string, familyPerson>& family, vector<string>& names, vector<int>& depth) {
    string line;
    getline(cin, line); // 读取并忽略第一行的换行符

    for (int i = 0; i < n; i++) {
        getline(cin, line);
        int d = 0;
        while (d < line.size() && line[d] == ' ') d++; // 计算层级深度
        depth[i] = d;
        string name = line.substr(d); // 获取成员名字
        names[i] = name;
        family[name].name = name; // 初始化成员信息
    }
}

// 构建家族树

/// @brief 构建家族树
/// @param n 
/// @param family 
/// @param names 
/// @param depth 
void buildFamilyTree(int n, unordered_map<string, familyPerson>& family, vector<string>& names, vector<int>& depth) {
    vector<string> stack_names; // 用于辅助构建家族树的栈
    for (int i = 0; i < n; i++) {
        while (stack_names.size() > depth[i]) {
            stack_names.pop_back(); // 弹出栈顶元素，直到栈顶元素的深度与当前成员一致
        }
        if (!stack_names.empty()) {
            string parent = stack_names.back(); // 获取当前成员的父辈
            family[names[i]].parent = parent;// 将当前成员的父辈信息添加到家族成员信息中
            family[parent].children.push_back(names[i]); // 将当前成员添加到父辈的子辈列表中
        }
        stack_names.push_back(names[i]); // 将当前成员压入栈中
    }
}

// 处理关系查询

/// @brief 处理关系查询
/// @param m 
/// @param family 
void processQueries(int m, unordered_map<string, familyPerson>& family) {
    string line;
    for (int i = 0; i < m; i++) {
        getline(cin, line);
        size_t pos = line.find(" is ");
        if (pos == string::npos) {
            // 格式不正确
            cout << "False\n";
            continue;
        }
        string X = line.substr(0, pos);
        size_t pos1 = line.find(" of ", pos);
        if (pos1 == string::npos) {
            // 格式不正确
            cout << "False\n";
            continue;
        }
        // 找到 " of " 后面的第一个非空格字符的位置
        size_t y_start = line.find_first_not_of(' ', pos1 + 4);
        size_t dot = line.find('.', y_start);
        if (dot == string::npos) {
            // 没有找到句号
            cout << "False\n";
            continue;
        }
        string Y = line.substr(y_start, dot - y_start);
        // 获取关系
        string relation_full = line.substr(pos + 5, pos1 - pos - 5);
        // 获取关系中的最后一个单词，即关系类型
        size_t last_space = relation_full.find_last_of(' ');
        string relation;
        if (last_space != string::npos) {
            relation = relation_full.substr(last_space + 1);
        } else {
            relation = relation_full;
        }

        // 判断关系是否成立
        bool flag = false;
        if (relation == "child") {
            // X是Y的子辈
            if (family.find(X) != family.end() && family[X].parent == Y) {
                if (X != Y) { // 父辈和子辈不能是同一个人
                    flag = true;
                }
            }
        } else if (relation == "parent") {
            // X是Y的父辈
            if (family.find(Y) != family.end() && family[Y].parent == X) {
                if (X != Y) {
                    flag = true;
                }
            }
        } else if (relation == "sibling") {
            // X和Y是同一个父辈的兄弟姐妹
            if (family.find(X) != family.end() && family.find(Y) != family.end()) {
                if (family[X].parent == family[Y].parent) {
                    flag = true;
                }
            } else {
                if (X == Y) {
                    flag = true;
                }
            }
        } else if (relation == "descendant") {
            // X是Y的子孙
            if (X == Y) {
                flag = true;
            } else {
                string current = (family.find(X) != family.end()) ? family[X].parent : "";
                while (!current.empty()) {
                    if (current == Y) {
                        flag = true;
                        break;
                    }
                    current = (family.find(current) != family.end()) ? family[current].parent : "";
                }
            }
        } else if (relation == "ancestor") {
            //X是Y的祖先
            if (X == Y) {
                flag = true;
            } else {
                string current = (family.find(Y) != family.end()) ? family[Y].parent : "";
                while (!current.empty()) {
                    if (current == X) {
                        flag = true;
                        break;
                    }
                    current = (family.find(current) != family.end()) ? family[current].parent : "";
                }
            }
        }
        cout << (flag ? "True" : "False") << "\n";
    }
}

int main() {
    int n, m;
    while (cin >> n >> m && (n != 0 || m != 0)) {
        unordered_map<string, familyPerson> family; // 存储家族成员信息的哈希表
        vector<string> names(n);             // 存储所有成员的名字
        vector<int> depth(n);                // 存储每个成员的层级深度

        reFamilyTree(n, family, names, depth);
        buildFamilyTree(n, family, names, depth);
        processQueries(m, family);

        cout << "\n";
    }
    return 0;
}