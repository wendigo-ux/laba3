#include "sort1_2.h"

void sort1_2(int *mass, int size)
{
    int i=0;
    int t=0;

    while(i<size-1)
    {
        if (mass[i]>mass[i+1])
        {t=mass[i];
            mass[i]=mass[i+1];
            mass[i+1]=t;
            i=0;
        }
        else
        {i=i+1;}
    }
}
