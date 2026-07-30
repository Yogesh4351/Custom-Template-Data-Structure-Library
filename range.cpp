#include<iostream>
using namespace std;

class range
{
private:
int start_at;
int end_at;
public:
range(int start_at,int end_at)
{
this->start_at=start_at;
this->end_at=end_at;
}

class Iterator //inner class
{
private:
int data;
public:
Iterator(int data)
{
this->data=data;
}
int operator*()
{
return this->data;
}
void operator++(int) //postfix
{
this->data=this->data+1;
}
void operator++()//prefix
{
this->data=this->data+1;
}
bool operator!=(Iterator other)
{
return this->data!=other.data;
}
};

Iterator begin()
{
Iterator iter(this->start_at);
return iter;
}
Iterator end()
{
Iterator iter(this->end_at);
return iter;
}
};

int main()
{
range r(10,15);
auto i=r.begin();
while(i!=r.end())
{
cout<<*i<<endl;
i++;
}
cout<<"------------just for saparation------"<<endl;
for(auto x:range(1,10)) cout<<x<<endl;
return 0;
}