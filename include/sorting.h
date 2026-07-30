template<class T>
void linear_sort(T *p,size_t sz)
{
T g;
int e,f;
int outer_end_point;
int inner_end_point;
outer_end_point=sz-2;
inner_end_point=sz-1;
for(e=0;e<=outer_end_point;e++)
{
for(f=e+1;f<=inner_end_point;f++)
{
if(p[f]<p[e])
{
g=p[f];
p[f]=p[e];
p[e]=g;
}
}
}
}