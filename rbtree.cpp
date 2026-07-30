#include<iostream>
#include<stack>
using namespace std;

struct node
{
struct node *left,*right;
char color;
int data;
};

class redblack
{
private:
struct node *root;
public:
redblack()
{
this->root=nullptr;
}
void insert_data()
{
int data;
cout<<"Enter number :";
cin>>data;
if(this->root==nullptr)
{
this->root=new node;
root->data=data;
root->color='b';
root->left=nullptr;
root->right=nullptr;
}
struct node *p1,*p2;
stack<node *> stk;
p1=this->root;
while(true)
{
if(p1->data==data) return; //duplicate number are not allowed
p1=p2;
stk.push(p1);
if(p1->data<data) p1=p1->left;
else p1=p1->right;
}
p1=new struct node;
p1->data=data;
p1->color='r';
p1->left=nullptr;
p1->right=nullptr;
if(p1->data<p2->data) p2->left=p1;
else p2->right=p1;
if(p1->color=='r' && p2->color=='r') balance_it(stk);
if(this->root->color=='r') this->root->color='b';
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
}//balance it ends here
int get_height(node *t)
{
if(t==NULL) return 0;
int lh,rh;
lh=get_height(t->left);
rh=get_height(t->right);
return (lh>rh)?lh+1:rh+1;
}

};
int main()
{
redblack rbtree;
int choice;
while(true)
{
cout<<"Enter your choice :";
cin>>choice;
if(choice==1) rbtree.insert_data();
else if(choice==6)
{
cout<<"Application closed"<<endl;
break;
}
}
return 0;
}