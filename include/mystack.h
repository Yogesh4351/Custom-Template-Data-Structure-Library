#pragma once
#include<vector>
using namespace std;
template<typename T>
class mystack
{
private:
vector<T> data;
public:
mystack()
{
}
mystack(mystack& other)
{
int size=other.data.size();
for(int i=0;i<size;++i) data.emplace_back(other.data[i]);
}
mystack(mystack const& other)
{
int size=other.data.size();
for(int i=0;i<size;++i) data.emplace_back(other.data[i]);
}
mystack(mystack &&other)
{
this->data=other.data;
other.data.resize(0);
}
mystack& operator=(mystack const& other)
{
int size=other.data.size();
for(int i=0;i<size;++i) data.emplace_back(other.data[i]);
return *this;
}
mystack& operator=(mystack &&other)
{
this->data=other.data;
other.data.resize(0);
return *this;
}
~mystack()
{
}
void push(T value)
{
data.emplace_back(value);
}
int size()
{
return data.size();
}
T top()
{
if(data.size()<0) throw exception();
return data[data.size()-1];
}
void pop()
{
if(data.size()==0) throw exception();
data.resize(data.size()-1);
}
bool empty()
{
return !data.size()>0;
}
};