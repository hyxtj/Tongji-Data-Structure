#include <iostream>
using namespace std;

const int MAX = 100000;

struct stu
{
    string name;
    string stu_id;
};

class stu_l
{
    public:
        stu stu_list[MAX];
        int size;

        stu_l() { size = 0; }
bool insert(string id,string name,int index)
{
    if(index <= 0|| index > size+1)
    {
        return 0;
    }
    
    for(int i = size+1;i > index;i--)
    {
        stu_list[i] = stu_list[i - 1];
    }
    size++;
    stu_list[index].name = name;
    stu_list[index].stu_id = id;
    return 1;
}

bool remove(int index)
{
    if(index <= 0|| index > size)
    {
        return 0;
    }
    for(int i = index;i < size;i++)
    {
        stu_list[i] = stu_list[i + 1];
    }
    size--;
    return 1;
}
bool check_id(string id)
{
    for(int i = 1;i <= size;i++)
    {
        if(stu_list[i].stu_id == id)
        {
            cout << i << " " << stu_list[i].stu_id << " " << stu_list[i].name    << endl;
            return 1;
        }
    }
    return 0;
}
bool check_name(string name)
{
    for(int i = 1;i <= size;i++)
    {
        if(stu_list[i].name == name)
        {
            cout << i << " " << stu_list[i].stu_id << " " << stu_list[i].name   << endl;
            return 1;
        }
    }
    return 0;
}
        void end()
        {
            cout << size<<endl;
        }
};

int main()
{
    int n;
    cin >> n;
    stu_l stulist;
    
    for (int i = 0; i < n; i++)
    {
        cin >> stulist.stu_list[i+1].stu_id >> stulist.stu_list[i+1].name;
    }
    stulist.size = n;
    while(1)
    {
        string op;
        cin >> op;
        if(op[0] == 'i')
        {
            int index;
            string name,id;
            cin >> index >> id >> name;
            if(stulist.insert(id,name,index))
                cout << 0<<endl;
            else 
                cout << -1<<endl;
        }
        else if(op[0] == 'r')
        {
            int index;
            cin >> index;
            if(stulist.remove(index))
                cout << 0<<endl;
            else 
                cout << -1<<endl;
        }
        else if(op[0] == 'c')
        {
            string op1;
            cin >> op1;
            if(op1 == "no")
            {
                string id;
                cin >> id;
                if(!stulist.check_id(id))
                    cout << -1<<endl;
            }
            else if(op1 == "name")
            {
                string name;
                cin >> name;
                if(!stulist.check_name(name))
                    cout << -1<<endl;
            }
        }
        else if(op[0] == 'e')
        {
            stulist.end();
            break;
        }
    }
}