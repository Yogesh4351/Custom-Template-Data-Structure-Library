#include<iostream>
#include<mystack.h>
using namespace std;

int main()
{
mystack<int> stk;
stk.push(10);
stk.push(20);
stk.push(30);
cout<<stk.size()<<endl;
while(!stk.empty())
{
cout<<stk.top()<<endl;
stk.pop();
}
return 0;
}