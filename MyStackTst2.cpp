#include<iostream>
#include<string>
#include<mystack.h>
using namespace std;

int main()
{
mystack<string> s;
s.push("Hemant");
s.push("vashi");
s.push("Umesh");
s.push("Arun");
s.push("Yogesh");
cout<<s.top()<<endl;
s.pop();
mystack<string> s2=move(s);
cout<<"Size 1:"<<s.size()<<endl;
cout<<"Size 2:"<<s2.size()<<endl;
while(!s2.empty())
{
cout<<s2.top()<<endl;
s2.pop();
}
return 0;
}