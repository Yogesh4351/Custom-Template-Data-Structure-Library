#include<iostream>
#include<mymap.h>


int main()
{
mymap<int,int> s;
s.insert(101,100000);
s.insert(102,200000);
s.insert(104,400000);
s.insert(106,600000);
s.insert(108,800000);
s.insert(111,111000);
bool flag;
int salary=s.find(112,flag);
if(flag) cout<<"salary of 112 is : "<<salary<<endl;
else cout<<"112 is not exist"<<endl;
return 0;
}