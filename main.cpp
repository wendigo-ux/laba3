#include <cstdio>
#include <cstdlib>
#include <ctime>

#ifdef _WIN32
#include <windows.h>
#endif

#include "arrays.h"
#include "sort1_2.h"
#include "sort1_3.h"
#include "sort1_4.h"
#include "sort1_5.h"
#include "sort1_6.h"

int main()
{
#ifdef _WIN32
    SetConsoleOutputCP(65001);
#endif

    srand(time(NULL));

    int size, minVal, maxVal;

    printf("Введите количество элементов массива: ");
    if (scanf("%d", &size) != 1 || size <= 0)
    {
        printf("Некорректный размер массива.\n");
        return 1;
    }

    printf("Введите минимальное значение диапазона: ");
    scanf("%d", &minVal);

    printf("Введите максимальное значение диапазона: ");
    scanf("%d", &maxVal);

    if (minVal > maxVal)
    {
        int temp = minVal;
        minVal = maxVal;
        maxVal = temp;
    }

    int *arr = new int[size];
    int *aux = new int[size];

    generateArray(arr, size, minVal, maxVal);

    if (size <= 50)
    {
        printf("\nСгенерированный массив:\n");
        printArray(arr, size);
    }

    clock_t start, end;
    double elapsed_sec, elapsed_ms;

    // 1. Простейшая сортировка (1.2)
    printf("\n----------- Простейшая сортировка (1.2) -----------\n");
    copyArray(arr, aux, size);
    start = clock();
    sort1_2(aux, size);
    end = clock();
    if (size <= 50) printArray(aux, size);
    elapsed_sec = (double)(end - start) / CLOCKS_PER_SEC;
    elapsed_ms = elapsed_sec * 1000.0;
    printf("Время сортировки: %.6f с (%.3f мс)\n", elapsed_sec, elapsed_ms);

    // 2. Обменная сортировка (1.3)
    printf("\n----------- Обменная сортировка (1.3) -----------\n");
    copyArray(arr, aux, size);
    start = clock();
    sort1_3(aux, size);
    end = clock();
    if (size <= 50) printArray(aux, size);
    elapsed_sec = (double)(end - start) / CLOCKS_PER_SEC;
    elapsed_ms = elapsed_sec * 1000.0;
    printf("Время сортировки: %.6f с (%.3f мс)\n", elapsed_sec, elapsed_ms);

    // 3. Сортировка вставками (1.4)
    printf("\n----------- Сортировка вставками (1.4) -----------\n");
    copyArray(arr, aux, size);
    start = clock();
    sort1_4(aux, size);
    end = clock();
    if (size <= 50) printArray(aux, size);
    elapsed_sec = (double)(end - start) / CLOCKS_PER_SEC;
    elapsed_ms = elapsed_sec * 1000.0;
    printf("Время сортировки: %.6f с (%.3f мс)\n", elapsed_sec, elapsed_ms);

    // 4. Сортировка выбором (1.5)
    printf("\n----------- Сортировка выбором (1.5) -----------\n");
    copyArray(arr, aux, size);
    start = clock();
    sort1_5(aux, size);
    end = clock();
    if (size <= 50) printArray(aux, size);
    elapsed_sec = (double)(end - start) / CLOCKS_PER_SEC;
    elapsed_ms = elapsed_sec * 1000.0;
    printf("Время сортировки: %.6f с (%.3f мс)\n", elapsed_sec, elapsed_ms);

    // 5. Сортировка слиянием (1.6)
    printf("\n----------- Сортировка слиянием (1.6) -----------\n");
    copyArray(arr, aux, size);
    start = clock();
    sort1_6(aux, size);
    end = clock();
    if (size <= 50) printArray(aux, size);
    elapsed_sec = (double)(end - start) / CLOCKS_PER_SEC;
    elapsed_ms = elapsed_sec * 1000.0;
    printf("Время сортировки: %.6f с (%.3f мс)\n", elapsed_sec, elapsed_ms);

    delete[] arr;
    delete[] aux;

    return 0;
}