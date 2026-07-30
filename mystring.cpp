//Mystring class

#include<iostream>
#include<string.h>
#include<sorting.h>
using namespace std;
class mystring
{
private:
char *ptr;
public:
mystring()
{
//cout<<"Default constructor"<<endl;
this->ptr=NULL;
}
mystring(const char* p)
{
//cout<<"paramterized constructor"<<endl;
this->ptr=new char[strlen(p)+1];
strcpy(this->ptr,p);
}

mystring(const mystring &other)
{
//cout<<"Copy constructor"<<endl;
this->ptr=new char[strlen(other.ptr)+1];
strcpy(this->ptr,other.ptr);
}
mystring(mystring &&other)
{
//cout<<"move constructor"<<endl;
this->ptr=other.ptr;
other.ptr=NULL;
}
mystring & operator=(const mystring &other)
{
//cout<<"Copy assingment operator="<<endl;
if(this->ptr!=NULL) delete []this->ptr;
this->ptr=new char[strlen(other.ptr)+1];
strcpy(this->ptr,other.ptr);
return *this;
}
mystring &operator=(mystring &&other)
{
//cout<<"move assingment operator="<<endl;
if(this->ptr!=NULL) delete [] this->ptr;
this->ptr=other.ptr;
other.ptr=NULL;
return *this;
}
~mystring()
{
//cout<<"Distructor"<<endl;
if(this->ptr!=NULL) delete [] this->ptr;
}

mystring operator+(mystring &other)
{
mystring tmp;
if(this->ptr==NULL && other.ptr==NULL) return tmp;
if(this->ptr==NULL) return other;
if(other.ptr==NULL) return *this;
size_t left_len=strlen(this->ptr);
size_t right_len=strlen(other.ptr);
tmp.ptr=new char[left_len+right_len+1];
strcpy(tmp.ptr,this->ptr);
strcpy(tmp.ptr+left_len,other.ptr);
return tmp;
}


bool operator==(mystring &other)
{
if(this->ptr==other.ptr) return true;
if(this->ptr==NULL) return false;
if(other.ptr==NULL) return false;
return strcmp(this->ptr,other.ptr)==0;
}
bool operator>(mystring &other)
{
if(this->ptr==other.ptr) return false;
if(this->ptr==NULL) return false;
if(other.ptr==NULL) return true;
return strcmp(this->ptr,other.ptr)>0;
}
bool operator<(mystring &other)
{
if(this->ptr==other.ptr) return false;
if(this->ptr==NULL) return false;
if(other.ptr==NULL) return true;
return strcmp(this->ptr,other.ptr)<0;
}
bool operator<=(mystring &other)
{
if(this->ptr==other.ptr) return true;
if(this->ptr==NULL) return true;
if(other.ptr==NULL) return false;
return strcmp(this->ptr,other.ptr)<=0;
}
bool operator>=(mystring &other)
{
if(this->ptr==other.ptr) return true;
if(this->ptr==NULL) return false;
if(other.ptr==NULL) return true;
return strcmp(this->ptr,other.ptr)>=0;
}
bool operator!=(mystring &other)
{
if(this->ptr==other.ptr) return false;
if(this->ptr==NULL) return true;
if(other.ptr==NULL) return true;
return strcmp(this->ptr,other.ptr)!=0;
}
class iterator
{
private:
char *p;
int index;
public:
iterator(int index,char* p)
{
//cout<<"Parametrized constructor of iterator"<<endl;
this->index=index;
this->p=p;
}
char operator*()
{
//cout<<"*operator"<<endl;
return this->p[this->index];
}
void operator++()
{
//cout<<"++operator"<<endl;
++(this->index);
}
void operator++(int)
{
//cout<<"++ operator"<<endl;
this->index++;
}
bool operator!=(iterator iter)
{
if(this->p==NULL) return false;
return this->p[this->index]!=iter.index;
}
};

iterator begin()
{
iterator iter(0,ptr);
return iter;
}
iterator end()
{
iterator iter('\0',NULL); //0 as '\0'
return iter;
}


friend ostream &operator<<(ostream &,mystring &);
friend istream &operator>>(istream &,mystring &);
};

ostream &operator<<(ostream &left,mystring &right)
{
if(right.ptr!=NULL) left<<right.ptr;
return left;
}

istream &operator>>(istream &in,mystring &right)
{
if(right.ptr!=NULL) delete [] right.ptr;
right.ptr=NULL;
#define STATIC_BUFFER_SIZE 5
char *ptr;
char *Buffer;
Buffer=new char[STATIC_BUFFER_SIZE];
size_t sz;
int offset=0;
int dynamic_buffer_size=0;
sz=0;
char m;
ptr=Buffer;
while(1)
{
if(sz==STATIC_BUFFER_SIZE)
{
dynamic_buffer_size=5;
ptr=new char[dynamic_buffer_size];
offset=dynamic_buffer_size;
}
else if(dynamic_buffer_size>0 && (sz-offset)==dynamic_buffer_size)
{
char *ptr2;
ptr2=new char[dynamic_buffer_size+5];
memcpy(ptr2,ptr,dynamic_buffer_size);
delete [] ptr;
ptr=ptr2;
dynamic_buffer_size=dynamic_buffer_size+5;
}
in.get(m);
if(m=='\n') break;
ptr[sz-offset]=m;
sz++;
}
if(sz==0) 
{
right.ptr=NULL;
return in;
}
else 
{
if(sz<=STATIC_BUFFER_SIZE)
{
right.ptr=new char[sz+1];
memcpy(right.ptr,Buffer,STATIC_BUFFER_SIZE);
right.ptr[sz]='\0';
if(dynamic_buffer_size>0) delete [] ptr;
}
else 
{
right.ptr=new char[sz+1];
memcpy(right.ptr,Buffer,STATIC_BUFFER_SIZE);
memcpy(right.ptr+offset,ptr,sz-offset);
right.ptr[sz]='\0';
}
}
return in;
}

int main()
{
/*
mystring s[10];
for(int i=0;i<=9;i++) 
{
cout<<"Enter a number :";
cin>>s[i];
}
linear_sort(s,10);
cout<<"Sorted output"<<endl;
for(int i=0;i<=9;i++) cout<<s[i]<<endl;
*/
mystring j;
for(auto k:j) cout<<k<<endl;
return 0;
}