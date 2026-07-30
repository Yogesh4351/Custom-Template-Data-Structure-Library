#include<iostream>
#include<fstream>
#include<stdlib.h>
#include<sstream> //for character stream 
#include<stack>
#include<queue>

using namespace std;

class avltree
{
private:
class node
{
private:
int key;
string value;
node *left;
node *right;
node(int key,string value)
{
this->key=key;
this->value=value;
this->left=NULL;
this->right=NULL;
}
friend class avltree;
};
node *root;
public:
avltree()
{
this->root=NULL;
}
avltree(avltree const &other)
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
avltree(avltree &&other)
{
this->root=other.root;
other.root=NULL;
}
avltree &operator=(avltree const &other)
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
avltree &operator=(avltree &&other)
{
if(this->root!=NULL) this->clear();
this->root=other.root;
other.root=NULL;
return *this;
}
~avltree()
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
string find(int key,bool &found)
{
string name;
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

void insert(int key,string value)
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
void print_height()
{
int height;
height=get_height(this->root);
cout<<"Height of the tree is "<<height<<endl;
}
void print_levels()
{
if(this->root==NULL) return;
int added=1;
int counter;
queue<node *> qq;
qq.push(this->root);
node *t;
while(!qq.empty())
{
counter=0;
for(int x=1;x<=added;++x)
{
t=qq.front();
qq.pop();
cout<<t->key<<" ";
if(t->left!=NULL)
{
qq.push(t->left);
counter++;
}
if(t->right!=NULL)
{
qq.push(t->right);
counter++;
}
} //for loop end
cout<<endl;
added=counter;
}
}
class Iterator
{
private:
stack<node *> stk;
public:
pair<int,string> operator*()
{

node *t=this->stk.top();
pair<int,string> pr(t->key,t->value);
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
friend class avltree;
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
void erase(int key)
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

void delete_student(avltree &tree)
{
int roll_number;
string name;
bool found;
cout<<"Enter a roll number to delete :";
cin>>roll_number;
name=tree.find(roll_number,found);
if(found)
{
tree.erase(roll_number);
cout<<"Student deleted"<<endl;
return;
}
else 
{
cout<<"Roll number doesn't exist"<<endl;
}
}

void search_student(avltree &tree)
{
int roll_number;
string name;
bool found;
cout<<"Enter roll number to found in tree ";
cin>>roll_number;
name=tree.find(roll_number,found);
if(found)
{
cout<<"Name of the roll number is :"<<name<<endl;
}
else
{
cout<<"Roll number doesn't exist in tree"<<endl;
}
}
void populate_data_structure(avltree &tree)
{
ifstream file("student.data");
if(file.fail()) return;
int roll_number;
string roll_number_string;
string name;
string line;
while(getline(file,line))
{
stringstream ss(line);
getline(ss,roll_number_string,',');
getline(ss,name);
roll_number=atoi(roll_number_string.c_str());
tree.insert(roll_number,name);
}
file.close();
}

void print_all_student(avltree &tree)
{
auto iter=tree.begin();
while(iter!=tree.end())
{
auto t=*iter;
cout<<t.first<<" "<<t.second<<endl;
iter++;
}
}
void test_code_tree()
{
avltree tree;
tree.insert(100,"ramesh kumar1");
tree.insert(102,"ramesh kumar2");
tree.insert(103,"ramesh kumar3");
tree.insert(11,"ramesh kumar4");
tree.insert(25,"ramesh kumar5");
tree.insert(70,"ramesh kumar4");
tree.insert(50,"ramesh kumar7");
tree.insert(10,"ramesh kumar8");
tree.insert(75,"ramesh kumar9");
while(true)
{
cout<<"1. search student "<<endl;
cout<<"2. Print All student "<<endl;
cout<<"3. Delete student "<<endl;
cout<<"many other options :"<<endl;
cout<<"10. exit"<<endl;
cout<<"Enter your choice : ";
int choice;
cin>>choice;
if(choice<=0 && choice>10) continue;
if(choice==1) search_student(tree);
else if(choice==2) print_all_student(tree);
else if(choice==3) delete_student(tree);
if(choice==10) break;
}
}

int main()
{
//test_code_tree();
avltree tree;
populate_data_structure(tree);
int choice;
while(true)
{
cout<<"1. search student "<<endl;
cout<<"2. Print All student "<<endl;
cout<<"3. Delete student "<<endl;
cout<<"many other options :"<<endl;
cout<<"10. exit"<<endl;
cout<<"Enter your choice : ";
cin>>choice;
if(choice<=0 && choice>10)
{
cout<<"Please Enter correct choice"<<endl;
return 0;
}
if(choice==1) search_student(tree);
else if(choice==2) print_all_student(tree);
else if(choice==3) delete_student(tree);
else if(choice==10) break;
}
return 0;
}