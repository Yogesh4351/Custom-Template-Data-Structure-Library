#pragma once
#include<stdexcept>
using namespace std;
template<typename T>
class my_list
{
private:
class node
{
T data; 
node* next;
node* previous;
public:
node(T data)
{
this->data=data;
this->next=nullptr;
this->previous=nullptr;
}
friend class my_list;
};
node* top;
node* bottom;
public:
my_list() //default constructor
{
this->top=nullptr;
this->bottom=nullptr;
}
my_list(const my_list &other) //copy constructor
{
this->top=nullptr;
this->bottom=nullptr;
for(node *t=other.top;t;t=t->next) this->add(t->data);
}
my_list(my_list &&other) //move constructor
{
if(this->top) this->clear();
this->top=nullptr;
this->bottom=nullptr;
this->top=other.top;
this->bottom=other.bottom;
other.top=nullptr;
other.bottom=nullptr;
}
my_list& operator=(const my_list &other) //copy assignment operator
{
this->top=nullptr;
this->bottom=nullptr;
for(node *t=other.top;t;t=t->next) this->add(t->data);
return *this;
}
my_list& operator=(my_list &&other) //move assignment operator
{
if(this->top) this->clear();
this->top=nullptr;
this->bottom=nullptr;
this->top=other.top;
this->bottom=other.bottom;
other.top=nullptr;
other.bottom=nullptr;
return *this;
}
~my_list() //destructor
{
this->clear();
}
void clear()
{
if(this->top)
{
node *t;
while(this->top)
{
t=this->top;
this->top=this->top->next;
delete t;
}
this->bottom=nullptr;
}
}
void add(T data)
{
if(this->top==nullptr)
{
this->top=new node(data);
this->bottom=this->top;
}
else 
{
node *t;
t=new node(data);
this->bottom->next=t;
t->previous=this->bottom;
this->bottom=this->bottom->next;
}
}
void insert(int index,T data)
{
node *tmp=new node(data);
if(index==0)
{
if(this->top==nullptr)
{
this->top=tmp;
this->bottom=this->top;
}
else 
{
tmp->next=this->top;
this->top->previous=tmp;
this->top=tmp;
}
}
else
{
node *p1=nullptr,*p2=nullptr;
p1=this->top;
for(int x=0;x<index;x++)
{
p2=p1;
if(p1==nullptr && p2==nullptr)
{
throw out_of_range("Invalid Index");
}
p1=p1->next;
}
if(p1==nullptr)
{
p2->next=tmp;
tmp->previous=p2;
this->bottom=tmp;
}
else 
{
p2->next=tmp;
p1->previous=tmp;
tmp->next=p1;
tmp->previous=p2;
}
} //else block ends
} //insert defination ends here

class Iterator
{
node *t;
public:
Iterator(node *t)
{
this->t=t;
}
T operator*()
{
return this->t->data;
}
void operator++()
{
this->t=this->t->next;
}
void operator++(int)
{
this->t=this->t->next;
}
void operator--()
{
this->t=this->t->previous;
}
void operator--(int)
{
this->t=this->t->previous;
}
bool operator!=(Iterator other)
{
return this->t!=nullptr;
}
};

Iterator begin()
{
Iterator iter(this->top);
return iter;
}
Iterator end()
{
Iterator iter(this->bottom);
return iter;
}
Iterator rbegin()
{
Iterator iter(this->bottom);
return iter;
}
Iterator rend()
{
Iterator iter(this->top);
return iter;
}
};