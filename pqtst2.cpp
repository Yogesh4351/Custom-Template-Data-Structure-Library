#include<iostream>
#include<pq.h>
using namespace std;

int my_comparator(pair<char,int> left,pair<char,int> right)
{
return left.second>right.second;
}
int my_search_comparator(pair<char,int> left,pair<char,int> right)
{
return left.first==right.first;
}
int main()
{
mypq<pair<char,int>> pq(my_comparator,my_search_comparator);
pq.push({'K',20});
pq.push({'V',40});
pq.push({'G',60});
pq.push({'A',10});
pq.push({'K',40});
pq.push({'Z',30});
int idx=pq.find({'K',30});
if(idx>=0)
{
cout<<"found at "<<idx<<endl;
pq.update({'U',35},idx);
}
while(!pq.empty())
{
auto x=pq.top();
pq.pop();
cout<<x.first<<","<<x.second<<endl;
}
return 0;
}