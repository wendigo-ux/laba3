#include "sort1_4.h"

void sort1_4(int *mass, int size)
{
    int k;
    int j;
    for(int i=0; i<size-1; i++)
    {k=mass[i+1];
        j=i;

        while(j>=0 && mass[j]>k)
        {mass[j+1]=mass[j];
            j=j-1;}
        mass[j+1]=k;}
}
