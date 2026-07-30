#include<iostream>
#include<stdint.h>
using namespace std;

class vec
{
private:
int faltu;
int *ptr;
uint32_t sz;
uint32_t capacity;
public:
vec()
{
cout<<"default constructor"<<endl;
this->ptr=NULL;
this->sz=0;
this->capacity=0;
this->faltu=0;
}
void push_back(uint32_t data)
{
if(capacity==0)
{
ptr=new int[1];
this->ptr[0]=data;
this->sz=1;
this->capacity=1;
return;
}
if(this->sz==this->capacity)
{
int *tmp;
int cp=this->capacity*2;
tmp=new int[cp];
for(int i=0;i<this->capacity;i++) tmp[i]=this->ptr[i];
delete [] this->ptr;
this->ptr=tmp;
this->capacity=cp;
}
this->ptr[this->sz]=data;
this->sz=this->sz+1;
}
int size()
{
return this->sz;
}
int at(uint32_t index)
{
if(index>=0 && index<this->sz)
{
return this->ptr[index];
}
else return 0;
}
~vec()
{
cout<<"Distructor"<<endl;
if(this->ptr!=NULL) delete [] this->ptr;
}


int &operator[](uint32_t index)
{
if(index>=0 && index<this->sz)
{
return this->ptr[index];
}
else 
{
return this->faltu;
}
}

vec(const vec &other) //copy constructor
{
if(other.ptr==NULL) return;
this->ptr=new int[other.sz];
this->sz=other.sz;
this->capacity=other.capacity;
for(int i=0;i<other.sz;i++) this->ptr[i]=other.ptr[i];
}
vec(vec &&other)  //move constructor
{
this->sz=other.sz;
this->capacity=other.capacity;
this->ptr=other.ptr;
other.sz=0;
other.capacity=0;
other.ptr=NULL;
}

vec &operator=(const vec &other) //copy assigment operator=
{
if(this->ptr!=NULL)
{
this->sz=0;
this->capacity=0;
delete [] this->ptr;
}
this->ptr=new int[other.sz];
this->sz=other.sz;
this->capacity=other.capacity;
for(int i=0;i<other.sz;i++) this->ptr[i]=other.ptr[i];
return *this;
}
vec &operator=(vec &&other) //move assignment operator=
{
if(this->ptr!=NULL)
{
this->sz=0;
this->capacity=0;
delete [] this->ptr;
}
this->sz=other.sz;
this->capacity=other.capacity;
this->ptr=other.ptr;
other.sz=0;
other.capacity=0;
other.ptr=NULL;
return *this;
}

void resize(int size)
{
int *tmp;
tmp=new int[size];
if(this->ptr!=NULL)
{
for(int i=0;i<this->sz;i++) tmp[i]=this->ptr[i];
//free(this->ptr); this is incorrect 
delete [] this->ptr;
}
this->ptr=tmp;
this->sz=size;
this->capacity=size;
}

};

int main()
{
vec vv;
vv.push_back(10);
vv.push_back(20);
cout<<vv.size()<<endl;
cout<<vv.at(0)<<endl;
cout<<vv.at(1)<<endl;
cout<<vv[0]<<endl;
cout<<vv[1]<<endl;
cout<<"------------------"<<endl;
cout<<vv[0]<<endl;
cout<<vv[1]<<endl;
cout<<"----------------------"<<endl;
vec v2;
v2.push_back(33);
v2.push_back(34);
v2.push_back(35);
v2.push_back(50);
v2.push_back(70);
for(int i=0;i<v2.size();i++) cout<<v2[i]<<endl;
vec v3(move(vv));
for(int i=0;i<v3.size();i++) cout<<v3[i]<<endl;
cout<<vv.size()<<endl;
cout<<v3.size()<<endl;
cout<<"----------------------"<<endl;
vec v4(v2);
cout<<v2.size()<<endl;
cout<<v4.size()<<endl;
v4[1]=20;
for(int i=0;i<v4.size();i++) cout<<v4[i]<<endl;
cout<<"----------------"<<endl;
vec pp;
pp=v4;
for(int i=0;i<v4.size();i++) cout<<v4[i]<<endl;
cout<<"size of v4 is "<<v4.size()<<endl;
cout<<"----------------"<<endl;
vec rr;
rr=move(v2);
cout<<"size of rr is "<<rr.size()<<endl;
cout<<"size of v2 is "<<v2.size()<<endl;
for(int i=0;i<rr.size();i++) cout<<v4[i]<<endl;
cout<<"------------------"<<endl;
vec tt;
tt.resize(10);
tt[0]=10;
tt[1]=20;
tt[2]=30;
tt[3]=40;
tt[4]=50;
tt[5]=60;
tt[6]=70;
tt[7]=80;
tt[8]=90;
tt[9]=100;
for(int i=0;i<tt.size();i++) cout<<tt[i]<<endl;
cout<<tt.size()<<endl;
cout<<"-----------------"<<endl;
vec cc;
cc.push_back(2);
cc.push_back(3);
cout<<cc.size()<<endl;
cc.resize(10);
cout<<cc.size()<<endl;
cc[2]=5;
cc[3]=9;
cc[4]=10;
cc[5]=11;
cc[6]=12;
cc[7]=13;
cc[8]=14;
cc[9]=15;
for(int i=0;i<cc.size();i++) cout<<cc[i]<<endl;
cout<<"Main is about to end"<<endl;
return 0;
}