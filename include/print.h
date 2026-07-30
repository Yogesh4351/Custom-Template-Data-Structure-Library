#pragma once
#include<stdio.h>

namespace praja
{
void newline()
{
printf("\n");
}
class monitor
{
private:
public:
monitor& operator<<(int p)
{
printf("%d",p);
return *this;
}
monitor& operator<<(char p)
{
printf("%c",p);
return *this;
}
monitor& operator<<(const char* p)
{
printf("%s",p);
return *this;
}
monitor& operator<<(double p)
{
printf("%f",p);
return *this;
}
monitor& operator<<(float p) 
{
printf("%lf",p);
return *this;
}
monitor& operator<<(void(*p)())
{
p();
return *this;
}
};
monitor likho;
}

