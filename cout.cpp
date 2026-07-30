#include<stdio.h>
namespace Praja
{
void newline()
{
printf("\n");
}
class monitor
{
public:
monitor &operator<<(int p)
{
printf("%d",p);
return *this;
}
monitor &operator<<(char p)
{
printf("%c",p);
return *this;
}
monitor &operator<<(const char *p)
{
printf("%s",p);
return *this;
}
monitor &operator<<(float p)
{
printf("%f",p);
return *this;
}
monitor &operator<<(double p)
{
printf("%lf",p);
return *this;
}
monitor &operator<<(void (*p)())
{
p();
return *this;
}
};
monitor likho; //mout is a global object 
}
using namespace Praja;
int main()
{
mout<<10<<newline<<1.10<<newline;
mout<<"God is Great"<<newline;
mout<<10.2f<<newline<<'A';
return 0;
}