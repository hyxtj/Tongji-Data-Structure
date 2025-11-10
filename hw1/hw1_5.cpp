#include <iostream>
#include <map>
#include <algorithm>
using namespace std;
const int maxn = 300;
map<string, int> mp{{"2",2},{"3",3},{"4",4},
                    {"5",5},{"6",6},{"7",7},
                    {"8",8},{"9",9},{"10",10},
                    {"J",11},{"Q",12},{"K",13},{"A",1}};

struct poker
{
    string color;
    string point;
    const bool operator<(const poker& b) const
    {
        return mp[point] < mp[b.point];
    }
};

class poker_group
{
    public:
        poker p[maxn];
        int len;
        poker_group()
        {
            len = 0;
        }
void append(poker a)
{
    p[len++] = a;
}
void revert()
{
    for(int i = 0;i < len / 2;i++)
    {
        poker tmp = p[i];
        p[i] = p[len - i - 1];
        p[len - i - 1] = tmp;
    }
}
void pop()
{
    if(len == 0)
    {
        cout << "NULL"<<endl;
        return;
    }
    cout << p[0].color << " " << p[0].point << endl;
    for(int i = 0;i < len - 1;i++)
    {
        p[i] = p[i+1];
    }
    len--;
}
        void print()
        {
            for(int i = 0;i < len;i++)
            {
                cout << p[i].color << " " << p[i].point << endl;
            }
        }
void extract(string color)
{
    poker new_group[maxn];
    int i = 0,j = 0;
    for(;i < len;i++)
    {
        if(p[i].color == color)
        {
            new_group[j++] = p[i];
        }
    }
    sort(new_group,new_group+j);
    for(i= 0;i <len;i++)
    {
        if(p[i].color != color)
        {
            new_group[j++] = p[i];
        }
    }
    for(i = 0;i < len;i++)
    {
        p[i] = new_group[i];
    }
}
};
int main()
{
    int n;
    scanf("%d",&n);
    poker_group pg;
    for(int i = 0;i < n;i++)
    {
        string choice;
        cin >>choice;
        if(choice == "Pop")
        {
            pg.pop();
        }
        else if(choice == "Append")
        {
            poker p;
            cin >> p.color >> p.point;
            pg.append(p);
        }
        else if(choice == "Revert")
        {
            pg.revert();
        }
        else if(choice == "Extract")
        {
            string color;
            cin >> color;
            pg.extract(color);
        }
    }
    pg.print();
}