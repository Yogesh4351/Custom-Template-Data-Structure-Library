#include<iostream>
#include<vector>
#include<pq.h>
#include<unordered_set>
#include<unordered_map>
using namespace std;

int my_comparator(pair<string,int> left,pair<string,int> right)
{
return left.second>right.second;
}
int my_search_comparator(pair<string,int> left,pair<string,int> right)
{
return left.first==right.first;
}
int main()
{
unordered_map<string,vector<pair<string,int>>> graph;
graph.insert({"A",{{"B",2},{"D",15},{"E",4}}});
graph.insert({"B",{{"C",1},{"D",8}}});
graph.insert({"C",{{"D",1}}});
graph.insert({"D",{}});
graph.insert({"E",{{"D",10}}});
mypq<pair<string,int>> pq(my_comparator,my_search_comparator);
cout<<"Enter source :";
string source;
cin>>source;
if(graph.find(source)==graph.end())
{
cout<<"Invalid Source "<<endl;
return 0;
}
cout<<"Enter a destination :";
string destination;
cin>>destination;
if(graph.find(destination)==graph.end())
{
cout<<"Invalid destination "<<endl;
return 0;
}
bool path_exist=false;
unordered_set<string> visited;
pq.push({source,0});
visited.insert(source);
pair<string,int> t;
while(!pq.empty())
{
element=pq.top();
pq.pop();
string V=t.first;
int D=t.second;
cout<<"Extract data : "<<V<<", "<<D<<endl;
if(V==destination)
{
cout<<"Distanation found D"<<endl;
path_exist=true;
break;
}
else
{
cout<<"Vector traversal"<<endl;
//traverse the vector of adjacent vertices
//unordered_map<string,vector<pair<string,int>>>::iterator iter=graph.find(V);
vector<pair<string,int>> vec=graph.find(V)->second;
for(auto x:vec)
{
int total_distance=D+x.second;
cout<<x.first<<", "<<x.second<<endl;
cout<<"Total distance "<<total_distance<<endl;
int idx=pq.find({x.first,x.second});
if(visited.find(x.first)!=visited.end() && total_distance>=pq.at(idx).second) continue;
else
{
//update D in pq
cout<<"idx "<<idx<<endl;
if(idx<0) pq.push({x.first,total_distance});
else
{
cout<<"Update "<<x.first<<", "<<total_distance<<endl;
pq.update({x.first,total_distance},idx);
}
cout<<"push in pq "<<x.first<<" , "<<total_distance<<endl;
visited.insert(x.first);
}
}

cout<<"Vector traversal ends "<<endl;
} 
}// while loop ends here
if(path_exist)
{
cout<<"Path is exist and Distance is "<<element.second<<endl;
}
else cout<<"Path not exits"<<endl;
return 0;
}