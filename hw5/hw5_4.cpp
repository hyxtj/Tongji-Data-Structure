#include <iostream>
#include <vector>
#include <unordered_map>
#include <unordered_set>
using namespace std;

class Solution {
public:
    /// @brief 计算两个字符矩阵之间的编辑距离
    /// @details 动态规划法，构建映射关系，记录已经访问过的位置，寻找置换环，计算置换环的长度
    /// @param old_chart 
    /// @param new_chart 
    /// @return 
    int solve(std::vector<std::vector<std::string>> &old_chart,
     std::vector<std::vector<std::string>> &new_chart) {
        int n = old_chart.size();
        int m = old_chart[0].size();
        
        // 构建映射关系
        unordered_map<string, pair<int, int>> target;
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < m; ++j) {
                target[old_chart[i][j]] = {i, j};
            }
        }
        
        // 记录已经访问过的位置
        vector<vector<bool>> visited(n, vector<bool>(m, false));
        int swaps = 0;
        // 寻找置换环
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < m; ++j) {
                if (!visited[i][j]) {
                    int cycle_length = 0;
                    int x = i, y = j;
                    while (!visited[x][y]) {
                        visited[x][y] = true;
                        cycle_length++;
                        // 找到下一个位置
                        auto [nx, ny] = target[new_chart[x][y]];
                        x = nx;
                        y = ny;
                    }
                    // 每个环的长度减1就是需要的交换次数
                    swaps += cycle_length - 1;
                }
            }
        }
        return swaps;
    }
};

// int main() {
//     int n, m;
//     std::cin >> n >> m;
//     std::vector<std::vector<std::string>> old_chart(n, std::vector<std::string>(m));
//     std::vector<std::vector<std::string>> new_chart(n, std::vector<std::string>(m));

//     for (int i = 0; i < n; i++) {
//         for (int j = 0; j < m; j++) {
//             std::cin >> old_chart[i][j];
//         }
//     }
//     for (int i = 0; i < n; i++) {
//         for (int j = 0; j < m; j++) {
//             std::cin >> new_chart[i][j];
//         }
//     }

//     Solution s;
//     std::cout << s.solve(old_chart, new_chart) << std::endl;
//     return 0;
// }