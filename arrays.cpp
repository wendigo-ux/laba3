#include "arrays.h"
#include <cstdio>
#include <cstdlib>

void generateArray(int *arr, int size, int minVal, int maxVal)
{
    for (int i = 0; i < size; i++)
    {
        arr[i] = minVal + rand() % (maxVal - minVal + 1);
    }
}

void copyArray(const int *src, int *dst, int size)
{
    for (int i = 0; i < size; i++)
    {
        dst[i] = src[i];
    }
}

void printArray(const int *arr, int size)
{
    for (int i = 0; i < size; i++)
    {
        printf("%d ", arr[i]);
    }
    printf("\n");
}