
#include<iostream>
#include<fstream>
#include<stdlib.h>
#include<sstream> //for character stream 
#include<stack>
#include<queue>
using namespace std;
template<typename T1,typename T2>
class mymap
{
private:
class node
{
private:
T1 key;
T2 value;
node *left;
node *right;
node(T1 key,T2 value)
{
this->key=key;
this->value=value;
this->left=NULL;
this->right=NULL;
}
friend class mymap;
};
node *root;
public:
mymap()
{
this->root=NULL;
}
mymap(mymap const &other)
{
if(other.root==NULL) return;
queue<node *> qq;
qq.push(other.root);
int added=0;
int counter;
node *t;
while(!qq.empty())
{
counter=0;
for(int i=1;i<=added;++i)
{
t=qq.front();
qq.pop();
this->insert(t->key,t->value);
if(t->left)
{
qq.push(t->left);
counter++;
}
if(t->right)
{
qq.push(t->right);
counter++;
}
}
added=counter;
}
}
mymap(mymap &&other)
{
this->root=other.root;
other.root=NULL;
}
mymap &operator=(mymap const &other)
{
if(this->root!=NULL) this->clear();
if(other.root==NULL) return *this;
queue<node *> qq;
node *t;
int counter;
qq.push(other.root);
int added=0;
while(!qq.empty())
{
counter=0;
for(int x=1;x<=added;++x)
{
t=qq.front();
qq.pop();
this->insert(t->key,t->value);
if(t->left)
{
qq.push(t->left);
counter++;
}
if(t->right)
{
qq.push(t->right);
counter++;
}
}
added=counter;
}
return *this;
}
mymap &operator=(mymap &&other)
{
if(this->root!=NULL) this->clear();
this->root=other.root;
other.root=NULL;
return *this;
}
~mymap()
{
this->clear();
}
void clear()
{
if(this->root==NULL) return;
queue<node*> qq;
node *t;
int added=1;
int counter;
qq.push(this->root);
while(!qq.empty())
{
counter=0;
for(int x=1;x<=added;++x)
{
t=qq.front();
qq.pop();
if(t->left)
{
qq.push(t->left);
counter++;
}
if(t->right)
{
qq.push(t->right);
counter++;
}
delete t;
}
added=counter;
}
this->root=NULL;
}
T2 find(T1 key,bool &found)
{
T2 name;
found=false;
if(root==NULL) return name;
node *t;
t=root;
while(t!=NULL)
{
if(t->key==key)
{
found=true;
name=t->value;
return name;
}
if(key<t->key) t=t->left;
else t=t->right;
}
return name;
}

void insert(T1 key,T2 value)
{
stack<node *> stk;
if(this->root==NULL) 
{
this->root=new node(key,value);
return;
}
node *p1,*p2;
p1=this->root;
while(p1)
{
if(key==p1->key) return;
p2=p1;
stk.push(p1);
if(key<p1->key) p1=p1->left;
else p1=p1->right;
}
p1=new node(key,value);
if(p1->key<p2->key) p2->left=p1;
else p2->right=p1;

balance_it(stk); //passing reference of stk
}
void balance_it(stack<node *> stk)
{
node *t,*a,*b;
node **ptr2ptr;
int left_height;
int right_height;
int diff;
while(!stk.empty())
{
t=stk.top();
stk.pop();
left_height=get_height(t->left);
right_height=get_height(t->right);
diff=left_height-right_height;
if(diff<=1 && diff>=-1) continue;
if(t==this->root) ptr2ptr=&(this->root);
else 
{
node *parent=stk.top();
if(parent->left==t) ptr2ptr=&(parent->left);
else ptr2ptr=&(parent->right);
}
//left is right heavy make it left is left heavy
if(left_height>right_height)
{
if(get_height(t->left->right)>get_height(t->left->left))
{
a=t->left;
b=a->right;
a->right=b->left;
b->left=a;
t->left=b;
}
a=t->left;
t->left=a->right;
a->right=t;
*ptr2ptr=a;
}
else 
{
if(get_height(t->right->left)>get_height(t->right->right))
{
a=t->right;
b=a->left;
a->left=b->right;
b->right=a;
t->right=b;
}
a=t->right;
t->right=a->left;
a->left=t;
*ptr2ptr=a;
}
}// loop ends
} //balance it ends
int get_height(node *t)
{
if(t==NULL) return 0;
int lh,rh;
lh=get_height(t->left);
rh=get_height(t->right);
return (lh>rh)?lh+1:rh+1;
}
class Iterator
{
private:
stack<node *> stk;
public:
pair<T1,T2> operator*()
{

node *t=this->stk.top();
pair<T1,T2> pr(t->key,t->value);
return pr;
}
void operator++()
{
auto t=this->stk.top();
this->stk.pop();
for(t=t->right;t!=NULL;t=t->left) this->stk.push(t);
}
void operator++(int)
{
auto t=this->stk.top();
this->stk.pop();
for(t=t->right;t!=NULL;t=t->left) this->stk.push(t);
}
bool operator!=(Iterator other)
{
return this->stk.size()!=other.stk.size();
}
friend class mymap;
};
Iterator begin()
{
Iterator iter;
for(auto t=this->root;t!=NULL;t=t->left) iter.stk.push(t); 
return iter;
}
Iterator end()
{
Iterator iter;
return iter;
}
void erase(T1 key)
{
stack<node *> stk;
node *t,*parent;
node *p1,*p2;
node **ptr2ptr;
t=this->root;
while(t)
{
if(key==t->key) break;
parent=t;
stk.push(t);
if(key<t->key) t=t->left;
else t=t->right;
}
if(t==NULL) return;
if(t==this->root) ptr2ptr=&(this->root);
else if(t==parent->left) ptr2ptr=&(parent->left);
else ptr2ptr=&(parent->right);
if(t->left==NULL && t->right==NULL) 
{
*ptr2ptr=NULL;
delete t;
balance_it(stk);
return;
}
if(t->right!=NULL)
{
for(p1=t->right;p1->left!=NULL;p1=p1->left) p2=p1;
stk.push(p1);
for(p1=t->right;p1->left!=NULL;p1=p1->left) 
{
stk.push(p1);
p2=p1;
}
if(p1==t->right)
{
p1->left=t->left;
*ptr2ptr=p1;
delete t;
}
else
{
p2->left=p1->right;
p1->right=t->right;
p1->left=t->left;
*ptr2ptr=p1;
delete t;
}
}
else
{
for(p1=t->left;p1->right!=NULL;p1=p1->right) p2=p1;
stk.push(p1);
for(p1=t->left;p1->right!=NULL;p1=p1->right) 
{
stk.push(p1);
p2=p1;
}
if(p1==t->left)
{
p1->right=t->right;
*ptr2ptr=p1;
delete t;
}
else
{
p2->left=p1->right;
p1->left=t->left;
p1->right=t->right;
*ptr2ptr=p1;
delete t;
}
}
balance_it(stk);
}
};

