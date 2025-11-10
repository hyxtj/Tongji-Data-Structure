
#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

/// @brief · 给定一个数组nums，和一个数组queries，其中queries[i]表示一个查询，返回queries[i]对应的子序列的最大长度。
/// @param n 
/// @param m 
/// @param nums 
/// @param queries 
/// @return 找到的最大长度的子序列
vector<int> find_max_length_subsequence(int n, int m, vector<int>& nums, vector<int>& queries) {
    // 步骤1：对nums数组进行排序
    sort(nums.begin(), nums.end());
    
    // 步骤2：计算前缀和数组
    //前缀和数组用于快速计算任意子序列的和
    vector<int> prefix_sum(n + 1, 0);
    for (int i = 0; i < n; ++i) {
        prefix_sum[i + 1] = prefix_sum[i] + nums[i];
    }
    
    // 步骤3：对于每个查询，找到子序列的最大长度
    vector<int> answer(m);
    for (int i = 0; i < m; ++i) {
        int query = queries[i];
        // Use binary search to find the maximum index j such that prefix_sum[j] <= query
        int left = 0, right = n;
        while (left < right) {
            int mid = left + (right - left + 1) / 2;
            if (prefix_sum[mid] <= query) {
                left = mid;
            } else {
                right = mid - 1;
            }
        }
        answer[i] = left;
    }
    
    return answer;
}

int main() {
    int n, m;
    cin >> n >> m;
    
    vector<int> nums(n);
    for (int i = 0; i < n; ++i) {
        cin >> nums[i];
    }
    
    vector<int> queries(m);
    for (int i = 0; i < m; ++i) {
        cin >> queries[i];
    }
    
    vector<int> answer = find_max_length_subsequence(n, m, nums, queries);
    
    for (int i = 0; i < m; ++i) {
        cout << answer[i] << " ";
    }
    cout << endl;
    
    return 0;
}