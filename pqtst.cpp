#include<pq.h>
#include<iostream>
using namespace std;

int my_comparator(int x,int y)
{
return x>y; //max heap 
}
int search(int x,int y)
{
return x==y;
}
int main()
{
mypq<int> pq(my_comparator,search);
pq.push(15);
pq.push(10);
pq.push(30);
pq.push(5);
pq.push(25);
int idx=pq.find(15);
if(idx>=0) 
{
cout<<"found at "<<idx<<endl;
int num=pq.at(idx);
cout<<num<<endl;
}
else cout<<idx<<endl;
cout<<"----------------"<<endl;
while(!pq.empty())
{
int x=pq.top();
pq.pop();
cout<<x<<endl;
}
return 0;
}