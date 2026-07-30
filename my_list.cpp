#include<iostream>
#include<mylist.h>
using namespace std;

int main()
{
my_list<string> list;
list.add("Yogesh");
cout<<"------------------"<<endl;
list.insert(1,"Raju");
list.insert(10,"tunna");
for(auto x:list) cout<<x<<endl;
return 0;
}