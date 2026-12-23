#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <string.h>

#ifdef _WIN32
#include <windows.h>
#endif

#include "arrays.h"
#include "sort1_2.h"
#include "sort1_3.h"
#include "sort1_4.h"
#include "sort1_5.h"
#include "sort1_6.h"

// тип массива, просто числа 0, 1, 2
enum TypeOderData
{
    ODERUP, // 0 - по возрастанию
    ODERDOWN, // 1 - по убыванию
    RANDOM // 2 - случайный
};

// одна строчка таблицы
struct DataSort
{
    char nameSort[100]; // название сортировки
    TypeOderData type; // какой был массив (0/1/2)
    int size; // сколько элементов
    double time; // время в мс
};

DataSort InfoTab[100]; // сама таблица (макс 100 строк)
int oderIX[100] = {0}; // массив номеров строк, переставляем именно его

// заполняем массив нужным способом
void zapolnMass(int *mass, int razmer, int minZ, int maxZ, TypeOderData tip)
{
    generateArray(mass, razmer, minZ, maxZ); // сначала рандом

        if (tip == ODERUP)
    {
        sort1_6(mass, razmer); // делаем по возрастанию через слияние
    }
    else if (tip == ODERDOWN)
    {
        sort1_6(mass, razmer);
        // разворачиваем задом наперёд, доходим до середины
        for (int i = 0; i < razmer / 2; i++)
        {
            int t = mass[i];
            mass[i] = mass[razmer - 1 - i];
            mass[razmer - 1 - i] = t;
        }
    }
    // если RANDOM, больше ничего не трогаем
}

// запускает нужную сортировку по номеру
void zapuskSort(int nomer, int *mass, int razmer)
{
    switch (nomer)
    {
    case 0: sort1_2(mass, razmer); return;
    case 1: sort1_3(mass, razmer); return;
    case 2: sort1_4(mass, razmer); return;
    case 3: sort1_5(mass, razmer); return;
    case 4: sort1_6(mass, razmer); return;
    default: return;
    }
}

// проверяю надо ли менять местами строки a и b по выбранному полю

int sravn(DataSort a, DataSort b, int field)
{
    switch (field)
    {
    case 1:
        // strcmp > 0 значит первая строка позже по алфавиту
        if (strcmp(a.nameSort, b.nameSort) > 0) return 1;
        return 0;
    case 2:
        if (a.type > b.type) return 1; // enum сравнивается как число
        return 0;
    case 3:
        if (a.size > b.size) return 1;
        return 0;
    case 4:
        if (a.time > b.time) return 1;
        return 0;
    default:
        return 0;
    }
}

// сортирует только индексы masIX, саму таблицу tab не двигаю
void SortInfoTab(DataSort *tab, int *masIX, int size, int field)
{
    // сбрасываю индексы в 0, 1, 2... перед новой сортировкой
    for (int i = 0; i < size; i++)
    {
        masIX[i] = i;
    }


    // если номер поля левый, просто выходим if (field < 1 || field > 4)
    {
        return;
    }

    // обычный пузырёк но надо сравнить и менять по masIXfor (int i = 0; i < size - 1; i++)
    {
        for (int j = 0; j < size - 1 - i; j++)
        {
            if (sravn(tab[masIX[j]], tab[masIX[j + 1]], field) == 1)
            {
                int t = masIX[j];
                masIX[j] = masIX[j + 1];
                masIX[j + 1] = t;
            }
        }
    }
}

// печать таблицы в порядке индексов из masIX
void pechatTab(DataSort *tab, int *masIX, int kolvo)
{
    printf("\n№\tТип\tРазмер\tВремя\t\tСортировка\n");
    for (int i = 0; i < kolvo; i++)
    {
        int id = masIX[i]; // настоящий номер строки в таблице
        printf("%d\t", i + 1);


        // переводим число из enum в нормальное слово
        if (tab[id].type == ODERUP)
            printf("возр\t");
        else if (tab[id].type == ODERDOWN)
            printf("убыв\t");
        else
            printf("случ\t");

        printf("%d\t%.3f\t\t%s\n", tab[id].size, tab[id].time, tab[id].nameSort);
    }
}

int main()
{
#ifdef _WIN32
    SetConsoleOutputCP(65001); // русский текст в консоли на винде
#endif
    srand(time(NULL)); // чтобы рандом каждый раз разный был

        // названия для записи в таблицуconst char *nazv[5] = {
        "Простейшая (1.2)",
        "Обменная (1.3)",
        "Вставками (1.4)",
        "Выбором (1.5)",
        "Слиянием (1.6)"
};
TypeOderData tipy[3] = {ODERUP, ODERDOWN, RANDOM};

// берём 2 размера чтобы сортировка по размеру была видна (int razm[2])
printf("Введите 2 размера массива: ");
if (scanf("%d %d", &razm[0], &razm[1]) != 2 || razm[0] <= 0 || razm[1] <= 0)
{
    printf("Ошибка ввода\n");
    return 1;
}
int stroka = 0; // куда в таблице писать следующую строку (всего выйдет 2*3*5=30)

// 1. по двум размерам for (int n = 0; n < 2; n++)
{
    int razmer = razm[n];

    // память в байтах; в cpp перед malloc надо писать (int *)
    int *ishodn = (int *)malloc(razmer * sizeof(int)); // исходник его не трогать
    int *kop = (int *)malloc(razmer * sizeof(int));    // рабочая копия
    if (ishodn == NULL || kop == NULL)
    {
        free(ishodn); // для NULL free ничего не делает
        free(kop);
        printf("Нет памяти\n");
        return 1;
    }

    // 2. по трём типам данных (возр, убыв, случ)
    for (int k = 0; k < 3; k++)
    {
        zapolnMass(ishodn, razmer, 1, 1000, tipy[k]);

        // 3. по пяти сортировкам
        for (int s = 0; s < 5; s++)
        {
            copyArray(ishodn, kop, razmer); // копируем до таймера

            clock_t start = clock();
            zapuskSort(s, kop, razmer);     // меряем тольюко саму сортировку
            clock_t end = clock();

            // тики -> секунды -> мс (double нужен чтобы не обрезало в 0)
            double vremya = (double)(end - start) / CLOCKS_PER_SEC * 1000.0;

            // записываем результат в таблицу; строку только через strcpy
            strcpy(InfoTab[stroka].nameSort, nazv[s]);
            InfoTab[stroka].type = tipy[k];
            InfoTab[stroka].size = razmer;
            InfoTab[stroka].time = vremya;
            stroka++;
        }
    }

    free(ishodn); // освобождаем память (раз заполняли через malloc)
    free(kop);
}

// заполняем индексы по порядку 0, 1, 2 и тд  для первого вывода     for (int i = 0; i < stroka; i++)
{
    oderIX[i] = i;
}

pechatTab(InfoTab, oderIX, stroka);

// меню работает пока не введут 0 (или буквы) int pole = 1;
while (pole != 0)
{
    printf("\nСортировать (1-имя, 2-тип, 3-размер, 4-время, 0-выход): ");
    if (scanf("%d", &pole) != 1)
    {
        pole = 0; // тип если ввели не числло, то все выходим
    }
    else if (pole >= 1 && pole <= 4)
    {
        SortInfoTab(InfoTab, oderIX, stroka, pole);
        pechatTab(InfoTab, oderIX, stroka);
    }
}

return 0;
}
