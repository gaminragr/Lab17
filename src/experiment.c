#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "arrays.h"
#include "sorts.h"
#include "experiment.h"

#ifdef _WIN32
#include <windows.h>
static double now_sec(void)
{
    LARGE_INTEGER f, c;
    QueryPerformanceFrequency(&f);
    QueryPerformanceCounter(&c);
    return (double)c.QuadPart / (double)f.QuadPart;
}
#else
static double now_sec(void)
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec + ts.tv_nsec * 1e-9;
}
#endif

#define N_ALGS  4
#define N_SIZES 3
#define N_TYPES 4

typedef void (*sort_fn)(int *, int);

static const char *alg_names[N_ALGS] = {"Выбором", "Пузырьковая", "Коктельная", "Вставками"};
static const sort_fn alg_funcs[N_ALGS] = {sort_select, sort_bubble, sort_kokteil, sort_insert};
static const int sizes[N_SIZES] = {100, 1000, 10000};
static const int runs[N_SIZES] = {50, 50, 10};
static const char *type_names[N_TYPES] = {"Случайный", "Частично отсорт.", "Обратный", "Почти отсорт."};

static void shuffle_ints(int *a, int n)
{
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int t = a[i]; a[i] = a[j]; a[j] = t;
    }
}

/* 0 - случайный, 1 - 75% на своих местах, 2 - обратный, 3 - не дальше 5 позиций */
static void generate(int *a, int n, int type)
{
    int i;
    switch (type) {
    case 0:
        full_array(a, n);
        break;
    case 1: {
        for (i = 0; i < n; i++) a[i] = i;
        int k = n / 4;                         /* 25% позиций перемешиваем */
        int *idx = (int *)malloc(n * sizeof(int));
        int *val = (int *)malloc(k * sizeof(int));
        for (i = 0; i < n; i++) idx[i] = i;
        shuffle_ints(idx, n);
        for (i = 0; i < k; i++) val[i] = a[idx[i]];
        shuffle_ints(val, k);
        for (i = 0; i < k; i++) a[idx[i]] = val[i];
        free(idx);
        free(val);
        break;
    }
    case 2:
        for (i = 0; i < n; i++) a[i] = n - i;
        break;
    case 3:
        for (i = 0; i < n; i++) a[i] = i;
        for (i = 0; i < n; i += 6) {           /* перемешивание в блоках по 6 */
            int len = (n - i < 6) ? n - i : 6;
            shuffle_ints(a + i, len);
        }
        break;
    }
}

static int is_sorted(const int *a, int n)
{
    for (int i = 1; i < n; i++)
        if (a[i - 1] > a[i]) return 0;
    return 1;
}

void run_experiment(void)
{
    double t[N_SIZES][N_TYPES][N_ALGS];
    int errors = 0;

    srand((unsigned)time(NULL));
    printf("Эксперимент запущен, подождите...\n");

    for (int s = 0; s < N_SIZES; s++) {
        int n = sizes[s];
        int *src = (int *)malloc(n * sizeof(int));
        int *work = (int *)malloc(n * sizeof(int));
        for (int ty = 0; ty < N_TYPES; ty++) {
            for (int al = 0; al < N_ALGS; al++) {
                double sum = 0.0;
                for (int r = 0; r < runs[s]; r++) {
                    generate(src, n, ty);
                    memcpy(work, src, n * sizeof(int));
                    double t0 = now_sec();
                    alg_funcs[al](work, n);
                    sum += now_sec() - t0;
                    if (!is_sorted(work, n)) errors++;
                }
                t[s][ty][al] = sum / runs[s];
            }
        }
        free(src);
        free(work);
    }

    FILE *csv = fopen("results.csv", "w");
    if (csv) fprintf(csv, "Алгоритм;Размер;Тип данных;Время (с);Относительная скорость\n");

    printf("\n%-12s %-7s %-17s %-12s %s\n", "Алгоритм", "Размер", "Тип данных", "Время (с)", "Относительная скорость");
    for (int s = 0; s < N_SIZES; s++)
        for (int ty = 0; ty < N_TYPES; ty++) {
            double best = t[s][ty][0];
            for (int al = 1; al < N_ALGS; al++)
                if (t[s][ty][al] < best) best = t[s][ty][al];
            for (int al = 0; al < N_ALGS; al++) {
                double rel = (t[s][ty][al] > 0) ? best / t[s][ty][al] : 1.0;
                printf("%-12s %-7d %-17s %-12.6f %.2f\n", alg_names[al], sizes[s], type_names[ty], t[s][ty][al], rel);
                if (csv)
                    fprintf(csv, "%s;%d;%s;%.6f;%.2f\n", alg_names[al], sizes[s], type_names[ty], t[s][ty][al], rel);
            }
        }
    if (csv) fclose(csv);

    printf("\nОтносительная скорость = время самого быстрого алгоритма / время данного\n");
    printf("(для одного размера и типа данных; 1.00 - самый быстрый).\n");
    if (errors) printf("ВНИМАНИЕ: обнаружено неотсортированных результатов: %d\n", errors);
    else printf("Проверка: все массивы отсортированы корректно. Таблица сохранена в results.csv\n");
}
