#include<iostream>
#include<fstream>
#include<stdio.h>

using namespace std;

int main()
{
char name[21];
int roll_number;
ofstream file("student.data");
for(int roll_number=1;roll_number<=5000;roll_number++)
{
sprintf(name,"Ramesh kumar %d",roll_number);
file<<roll_number;
file<<",";
file<<name;
file<<'\n';
}
file.close();
return 0;
}