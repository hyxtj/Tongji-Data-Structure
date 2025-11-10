#include <iostream>
#include <map>
using namespace std;


int judge(string s,map<char,int> mp)
{
    int len = s.length();
    for(int i = 0; i < len-1; i++)
    {
        char temp = s[i];
        for(int j = i+1; j < len; j++)
            if (mp[s[j]] < mp[s[i]])
            {
                if (mp[s[j]]>mp[temp])
                    return 0;
                temp = s[j];
            }
    }
    return 1;
}



int main()
{
    map<char,int> mp;
    string in;
    cin >> in;
    for(int i = 0; i < in.length(); i++)
        mp[in[i]] = i;
    
    while(cin >> in)
    {
        judge(in,mp) ? cout << "yes" : cout << "no";
        cout << endl;
    }
    return 0;
    
}