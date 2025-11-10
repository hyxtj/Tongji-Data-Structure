#include <iostream>
using namespace std;
    
const int MAX = 1e6;
int dp[MAX];
    
int main()
{
    int n,k;
    cin >> n >> k;       //读取n和k
    for(int i = 0; i < n; i++)
        scanf("%d",&dp[i]); //读取n个数

    for(int i = 0; i < n; i++)
        cout << dp[((i+n-k)%n+n)%n] << " "; //输出结果
    
    cout << endl;
    return 0;
    
}

    void reverse(int* nums, int start, int end) {
        while (start < end) {
            swap(nums[start], nums[end]);
            start += 1;
            end -= 1;
        }
    }

    void rotate(int* nums, int n,int k) {
        k %= n;
        reverse(nums, 0, k - 1);
        reverse(nums, k, n - 1);
        reverse(nums, 0, n - 1);
    }
