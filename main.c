/* Лаб. 17: сортировки и вычислительные эксперименты */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

int *full_array(int *ptrarr, int n)
{
    for (int i = 0; i < n; i++)
        ptrarr[i] = rand() % 100000;
    return ptrarr;
}

int put_array(int *ptrarr, int n)
{
    for (int i = 0; i < n; i++)
        printf("%d ", ptrarr[i]);
    printf("\n");
    return n;
}

static void swap(int *a, int *b)
{
    int t = *a;
    *a = *b;
    *b = t;
}

void sort_bubble(int *ptrarr, int n)
{
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - 1 - i; j++)
            if (ptrarr[j] > ptrarr[j + 1])
                swap(&ptrarr[j], &ptrarr[j + 1]);
}

void sort_kokteil(int *ptrarr, int n)
{
    int left = 1, right = n - 1;
    while (left <= right) {
        for (int j = left; j <= right; j++)      /* проход вправо */
            if (ptrarr[j] < ptrarr[j - 1])
                swap(&ptrarr[j], &ptrarr[j - 1]);
        right--;
        for (int j = right; j >= left; j--)      /* проход влево */
            if (ptrarr[j] < ptrarr[j - 1])
                swap(&ptrarr[j], &ptrarr[j - 1]);
        left++;
    }
}

void sort_select(int *ptrarr, int n)
{
    for (int i = 0; i < n - 1; i++) {
        int imin = i;
        for (int j = i + 1; j < n; j++)
            if (ptrarr[j] < ptrarr[imin])
                imin = j;
        swap(&ptrarr[i], &ptrarr[imin]);
    }
}

void sort_insert(int *ptrarr, int n)
{
    for (int i = 1; i < n; i++) {
        int temp = ptrarr[i];
        int j = i;
        while (j > 0 && ptrarr[j - 1] > temp) {
            ptrarr[j] = ptrarr[j - 1];
            j--;
        }
        ptrarr[j] = temp;
    }
}

#define MAX_GAPS 1024

static int cmp_int(const void *a, const void *b)
{
    int x = *(const int *)a, y = *(const int *)b;
    return (x > y) - (x < y);
}

int gaps_shell(int n, int *gaps)
{
    int cnt = 0;
    for (int d = n / 2; d >= 1; d /= 2)
        gaps[cnt++] = d;
    for (int i = 0; i < cnt / 2; i++) {       /* разворот: по возрастанию */
        int t = gaps[i];
        gaps[i] = gaps[cnt - 1 - i];
        gaps[cnt - 1 - i] = t;
    }
    return cnt;
}

int gaps_hibbard(int n, int *gaps)
{
    int cnt = 0;
    for (long long d = 1; d < n; d = d * 2 + 1)
        gaps[cnt++] = (int)d;
    return cnt;
}

int gaps_sedgewick(int n, int *gaps)
{
    int cnt = 0;
    for (int k = 0; ; k++) {
        long long d;
        if (k % 2 == 0)
            d = 9LL * (1LL << k) - 9LL * (1LL << (k / 2)) + 1;
        else
            d = 8LL * (1LL << k) - 6LL * (1LL << ((k + 1) / 2)) + 1;
        if (d >= n) break;
        gaps[cnt++] = (int)d;
    }
    return cnt;
}

int gaps_pratt(int n, int *gaps)
{
    int cnt = 0;
    for (long long p = 1; p < n; p *= 2)
        for (long long d = p; d < n; d *= 3)
            gaps[cnt++] = (int)d;
    qsort(gaps, cnt, sizeof(int), cmp_int);
    return cnt;
}

int gaps_ciura(int n, int *gaps)
{
    static const int base[] = {1, 4, 10, 23, 57, 132, 301, 701, 1750};
    int cnt = 0;
    long long d = 0;
    for (int i = 0; i < 9; i++) {
        if (base[i] >= n) return cnt;
        gaps[cnt++] = base[i];
        d = base[i];
    }
    for (;;) {                                /* продолжение: d = 2.25 * d */
        d = d * 9 / 4;
        if (d >= n) break;
        gaps[cnt++] = (int)d;
    }
    return cnt;
}

int gaps_fibonacci(int n, int *gaps)
{
    int cnt = 0;
    long long a = 1, b = 2;
    while (a < n) {
        gaps[cnt++] = (int)a;
        long long c = a + b;
        a = b;
        b = c;
    }
    return cnt;
}

long long sort_shell(int *ptrarr, int n, const int *gaps, int cnt)
{
    long long cmp = 0;
    for (int g = cnt - 1; g >= 0; g--) {      /* от большего шага к меньшему */
        int d = gaps[g];
        for (int i = d; i < n; i++) {
            int temp = ptrarr[i];
            int j = i;
            while (j >= d) {
                cmp++;
                if (ptrarr[j - d] > temp) {
                    ptrarr[j] = ptrarr[j - d];
                    j -= d;
                } else break;
            }
            ptrarr[j] = temp;
        }
    }
    return cmp;
}

/* ДЗ, вариант 4: влияние выбора шага на скорость сортировки Шелла
 * для фиксированного размера выборки n. Результаты - в shell_results.csv. */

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

typedef int (*gaps_fn)(int, int *);

static void print_pad(const char *s, int width)   /* выравнивание с учётом UTF-8 */
{
    int len = 0;
    for (const char *p = s; *p; p++)
        if (((unsigned char)*p & 0xC0) != 0x80) len++;
    printf("%s", s);
    for (int i = len; i < width; i++) putchar(' ');
}

void run_shell_experiment(int n)
{
    static const char *names[6] = {"Шелла (N/2)", "Хиббарда", "Седжвика", "Пратта", "Циура", "Фибоначчи"};
    static const gaps_fn funcs[6] = {gaps_shell, gaps_hibbard, gaps_sedgewick, gaps_pratt, gaps_ciura, gaps_fibonacci};
    const int RUNS = 20;
    double tm[6];
    long long cmp[6];
    int ngaps[6];
    int errors = 0;
    int gaps[MAX_GAPS];

    srand((unsigned)time(NULL));
    int *src = (int *)malloc(n * sizeof(int));
    int *work = (int *)malloc(n * sizeof(int));
    if (!src || !work) {
        printf("Ошибка выделения памяти\n");
        free(src); free(work);
        return;
    }

    for (int q = 0; q < 6; q++) {
        int cnt = funcs[q](n, gaps);
        double sum = 0.0;
        long long csum = 0;
        srand(12345);                       /* одни и те же данные для всех последовательностей */
        for (int r = 0; r < RUNS; r++) {
            full_array(src, n);
            memcpy(work, src, n * sizeof(int));
            double t0 = now_sec();
            csum += sort_shell(work, n, gaps, cnt);
            sum += now_sec() - t0;
            if (!is_sorted(work, n)) errors++;
        }
        tm[q] = sum / RUNS;
        cmp[q] = csum / RUNS;
        ngaps[q] = cnt;
    }
    free(src);
    free(work);

    double best = tm[0];
    for (int q = 1; q < 6; q++)
        if (tm[q] < best) best = tm[q];

    FILE *csv = fopen("shell_results.csv", "w");
    if (csv) fprintf(csv, "Последовательность;Размер;Число шагов;Время (с);Сравнений;Относительная скорость\n");

    printf("\nСортировка Шелла, N = %d, случайные данные, %d запусков\n\n", n, RUNS);
    print_pad("Последовательность", 20); print_pad("Шагов", 7);
    print_pad("Время (с)", 12); print_pad("Сравнений", 14); printf("Относительная скорость\n");
    for (int q = 0; q < 6; q++) {
        double rel = (tm[q] > 0) ? best / tm[q] : 1.0;
        print_pad(names[q], 20);
        printf("%-7d%-12.6f%-14lld%.2f\n", ngaps[q], tm[q], cmp[q], rel);
        if (csv) fprintf(csv, "%s;%d;%d;%.6f;%lld;%.2f\n", names[q], n, ngaps[q], tm[q], cmp[q], rel);
    }
    if (csv) fclose(csv);
    printf("\nОтносительная скорость = время самой быстрой последовательности / время данной.\n");
    if (errors) printf("ВНИМАНИЕ: неотсортированных результатов: %d\n", errors);
    else printf("Проверка: все массивы отсортированы корректно. Таблица сохранена в shell_results.csv\n");
}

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
    printf("3 - ДЗ: влияние выбора шага на скорость сортировки Шелла\n");
    printf("Выбор: ");
    if (scanf("%d", &mode) != 1) return 1;

    if (mode == 1) single_measure();
    else if (mode == 2) run_experiment();
    else if (mode == 3) {
        int n;
        printf("Введите размер массива (например, 100000): ");
        if (scanf("%d", &n) != 1 || n < 10) {
            printf("Некорректный размер\n");
            return 1;
        }
        run_shell_experiment(n);
    }
    else printf("Неизвестный режим\n");
    return 0;
}
