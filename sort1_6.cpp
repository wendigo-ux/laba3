#include "sort1_6.h"

void slianie(int *Mass, int *Massdop, int nach1, int kon1, int kon2)
{
    int i = nach1;
    int j = kon1 + 1;
    int m = nach1;

    // Сравнение элементов из двух серий:
    while (i <= kon1 && j <= kon2)
    {
        if (Mass[i] <= Mass[j])
        {
            Massdop[m] = Mass[i];
            i++;
        }
        else
        {
            Massdop[m] = Mass[j];
            j++;
        }
        m++;
    }

    // Если остались элементы в первой серии:
    while (i <= kon1)
    {
        Massdop[m] = Mass[i];
        i++;
        m++;
    }

    // Если остались элементы во второй серии:
    while (j <= kon2)
    {
        Massdop[m] = Mass[j];
        m++;
        j++;
    }

    // Копируем и возвращаем результаты в исходный массив.
    for (int k = nach1; k <= kon2; k++)
    {
        Mass[k] = Massdop[k];
    }
}

void Sortirovka(int *Mass, int *Massdop, int nach, int kon)
{
    if (nach >= kon)
    {
        return;
    }

    int ser = (nach + kon) / 2;
    Sortirovka(Mass, Massdop, nach, ser);
    Sortirovka(Mass, Massdop, ser + 1, kon);
    slianie(Mass, Massdop, nach, ser, kon);
}

void sort1_6(int *Mass, int size)
{
    int *Massdop = new int[size];
    Sortirovka(Mass, Massdop, 0, size - 1);
    delete[] Massdop;
}