#pragma once
#include<iostream>
#include<vector>
using namespace std;
template<typename T>
class mypq
{
private:
vector<T> data;
int(*ptr2func)(T,T);
int(*ptr2sear)(T,T);
public:
mypq(int(*ptr2func)(T,T),int(*ptr2sear)(T,T))
{
this->ptr2func=ptr2func;
this->ptr2sear=ptr2sear;
}
void push(T val)
{
data.push_back(val);
int child_index=data.size()-1;
T g;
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
T top()
{
if(data.size()==0) throw string("queue is empty");
return data[0];
}
int find(T element)
{
int idx=0;
while(idx<data.size())
{
if(ptr2sear(data[idx],element)) return idx;
++idx;
}
return -1;
}

T at(int index)
{
if(index>=0 && index<data.size()) return data[index];
else throw string("Out of bound index"); 
}

void update(T element,int idx)
{
if(data.size()==0) return;
data[idx]=element;
int parent_index=(idx-1)/2;
parent_index=idx;
int left_child_index;
int right_child_index;
int compare_with_index;
T g;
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
else break;
}
int child_index=idx;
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
T g;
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
