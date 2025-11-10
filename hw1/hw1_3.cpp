#include <iostream>
using namespace std;

const int maxn = 5005;


class polynomial
{
    public:
        long long poly[maxn] = {0};
        int len = 0;
        void init_poly(int n)
        {
            long long p;
            int e;
            for(int i=0; i<n; i++)
            {
                scanf("%lld %d", &p, &e);
                poly[e] = p;
            }
            len = e;
        }

        void print_poly()
        {
            if(len == 0)
                return ;
            for(int i = 0;i <=len; i++)
            {
                if(poly[i])
                {
                    printf("%lld %d ", poly[i], i);
                }
            }
        }

polynomial operator + (const polynomial &b)
{
    polynomial c;
    c.len = max(len, b.len);
    for(int i=0; i<=c.len; i++)
    {
        c.poly[i] = poly[i] + b.poly[i];
    }
    while(c.poly[c.len] == 0)
    {
        c.len--;
    }
    return c;
}

polynomial operator * (const polynomial &b)
{
    polynomial c;
    c.len = len + b.len;
    for(int i=0; i<=len; i++)
    {
        for(int j=0; j<=b.len; j++)
        {
            c.poly[i+j] += poly[i] * b.poly[j];
        }
    }
    while(c.poly[c.len] == 0)
    {
        c.len--;
    }
    return c;
}

};

int main()
{
    polynomial a,b,c,d;
    int n,m;
    scanf("%d", &n);
    a.init_poly(n);
    scanf("%d", &m);
    b.init_poly(m);
    c = a + b;
    d = a * b;
    int choice;
    scanf("%d", &choice);
    switch(choice)
    {
        case 0:
            c.print_poly();
            break;
        case 1:
            d.print_poly();
            break;
        case 2:
            c.print_poly();
            printf("\n");
            d.print_poly();
            break;
    }
    return 0;
}
