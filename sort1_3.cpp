#include <stdio.h>
#include "sort1_3.h"

void sort1_3(int *Mass, int size)
{
    int j;
    int t;
    for(int i=0;i<size-1; i++)
    {j=i;
        while(j>=0 && Mass[j]>Mass[j+1])
        {   t=Mass[j];
            Mass[j]=Mass[j+1];
            Mass[j+1]=t;
            j=j-1;
        }
    }
}
