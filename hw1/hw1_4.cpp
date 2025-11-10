#include<iostream>
using namespace std;

const int maxn = 10000;

class BigInteger{
    public:
        int num_array[maxn];
        
        //高精度加法
        BigInteger operator+(const BigInteger& b)
        {
            BigInteger res;
            int carry = 0;
            for(int i = 0;i < maxn;i++)
            {
                res.num_array[i] = num_array[i] + b.num_array[i] + carry;
                carry = res.num_array[i] / 10;
                res.num_array[i] %= 10;
            }
            return res;
        } 

        BigInteger operator*(int a)
        {
            BigInteger res;
            for(int i = 0;i < maxn;i++)
            {
                res.num_array[i] = num_array[i] * a;
            }
            for(int i = 0;i < maxn;i++)
            {
                res.num_array[i+1] += res.num_array[i] / 10;
                res.num_array[i] %= 10;
            }
            return res;
        }

        void print()
        {
            int i = maxn - 1;
            while(i > 0 && num_array[i] == 0)
            {
                i--;
            }
            for(;i >= 0;i--)
            {
                cout << num_array[i];
            }
            cout << endl;
        }

        void init()
        {
            for(int i = 0;i < maxn;i++)
            {
                num_array[i] = 0;
            }
        }
        void init(int n)
        {
            init();
            num_array[0] = n%10;
            num_array[1] = n/10;
            
        }

        BigInteger& operator+=(const BigInteger& b)
        {
            *this = *this + b;
            return *this;
        }
        BigInteger& operator*=(int a)
        {
            *this = *this * a;
            return *this;
        }
};


int main()
{
    int n,a;
    BigInteger sum ;
    cin >> n >> a;

    sum.init();
    BigInteger temp;
    temp.init(a);
    
    for(int i = 1;i <= n;i++)
    {
        sum += temp*i;
        temp*= a;
    }

    sum.print();
}