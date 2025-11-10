#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

class Solution {
public:
    string largestNumber(vector<int>& nums) {
        // 将整数数组转换为字符串数组
        vector<string> nums_str;
        for (int num : nums) {
            nums_str.push_back(to_string(num));
        }
        
        // 自定义排序规则
        sort(nums_str.begin(), nums_str.end(), [](const string& a, const string& b) {
            return a + b > b + a;
        });
        
        // 拼接结果
        string result;
        for (const string& num : nums_str) {
            result += num;
        }
        
        // 处理特殊情况：所有数字都是0
        if (result[0] == '0') {
            return "0";
        }
        
        return result;
    }
};

// 以下为测试代码，提交时不需要包含
int main() {
    int n;
    cin >> n;
    vector<int> nums(n);
    for (int i = 0; i < n; ++i) {
        cin >> nums[i];
    }
    Solution s;
    cout << s.largestNumber(nums) << endl;
    return 0;
}