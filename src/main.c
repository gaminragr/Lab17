#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "arrays.h"
#include "sorts.h"
#include "experiment.h"

static void single_measure(void)
{
    int size;
    printf("Введите размер массива: ");
    if (scanf("%d", &size) != 1 || size <= 0) {
        printf("Некорректный размер\n");
        return;
    }
    int *ptrarr = (int *)malloc(size * sizeof(int));
    if (!ptrarr) {
        printf("Ошибка выделения памяти\n");
        return;
    }

    full_array(ptrarr, size);
    if (size <= 30) put_array(ptrarr, size);

    clock_t t = clock();
    sort_insert(ptrarr, size);
    double time = (clock() - t) * 1. / CLOCKS_PER_SEC;

    if (size <= 30) put_array(ptrarr, size);
    printf("Время сортировки вставками: %f с\n", time);
    free(ptrarr);
}

int main(void)
{
    int mode;
    srand((unsigned)time(NULL));
    printf("1 - замер времени сортировки вставками для заданного размера\n");
    printf("2 - вычислительный эксперимент (протокол)\n");
    printf("Выбор: ");
    if (scanf("%d", &mode) != 1) return 1;

    if (mode == 1) single_measure();
    else if (mode == 2) run_experiment();
    else printf("Неизвестный режим\n");
    return 0;
}
