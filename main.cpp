#include <stdio.h>
#include "sort1_3.h"

int main()
{
    int Mass[10]={10,9,8,7,6,5,4,3,2,1};
    sort1_3(Mass,10);
    for (int i=0; i<10; i++)
    {
        printf("%d ", Mass[i]);
    }
    return 0;
}