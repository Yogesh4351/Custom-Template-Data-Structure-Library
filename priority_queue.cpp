#include<iostream>
#include<vector>
using namespace std;


class mypq
{
private:
vector<int> data;
int(*ptr2func)(int,int);
public:
mypq(int(*ptr2func)(int,int))
{
this->ptr2func=ptr2func;
}
void push(int val)
{
data.push_back(val);
int child_index=data.size()-1;
int g;
while(child_index>0)
{
int parent_index=(child_index-1)/2;
if(!ptr2func(data[child_index],data[parent_index]))
{
g=data[child_index];
data[child_index]=data[parent_index];
data[parent_index]=g;
child_index=parent_index;
}
else break;
}
}
bool empty()
{
return data.size()==0;
}
int top()
{
if(data.size()==0) throw string("queue is empty");
return data[0];
}
void pop()
{
if(data.size()==0) throw string("queue is empty");
if(data.size()==1)
{
data.resize(0);
return;
}
int upper_bound=data.size()-1;
data[0]=data[upper_bound];
data.resize(data.size()-1);
int parent_index=0;
int left_child_index;
int right_child_index;
int compare_with_index;
int g;
while(parent_index<data.size())
{
left_child_index=(parent_index*2)+1;
right_child_index=(parent_index*2)+2;
if(left_child_index>=data.size()) break;
if(right_child_index>data.size())
{
compare_with_index=left_child_index;
}
else
{
if(!ptr2func(data[left_child_index],data[right_child_index]))
{
compare_with_index=left_child_index;
}
else compare_with_index=right_child_index;
}
if(!ptr2func(data[compare_with_index],data[parent_index]))
{
g=data[parent_index];
data[parent_index]=data[compare_with_index];
data[compare_with_index]=g;
parent_index=compare_with_index;
}
else 
{
break;
}
}
}
};

int my_comparetor(int p,int q)
{
//return p<q; (max heap will be created)
return p>q;
}
int main()
{
mypq pq(my_comparetor);
pq.push(10);
pq.push(40);
pq.push(5);
pq.push(30);
pq.push(25);
pq.push(20);
while(!pq.empty())
{
int x=pq.top();
pq.pop();
cout<<x<<endl;
}
return 0;
}