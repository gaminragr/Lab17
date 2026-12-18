#include "sorts.h"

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
