#include "sort1_5.h"

void sort1_5(int *Mass, int size)
{
    int k;
    int maxindex;
    int i;
    for(int last=size-1; last>0; last--)
    {maxindex=0;

        for(i=1;i<=last; i++)
        {
            if (Mass[i]>Mass[maxindex])
            maxindex=i;
        }
    k=Mass[maxindex];
    Mass[maxindex]=Mass[last];
    Mass[last]=k;}
}