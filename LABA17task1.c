#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>

void sort_bubble(int* ptrarr, int n);
void sort_kokteil(int* ptrarr, int n);
void sort_select(int* ptrarr, int n);
void sort_insert(int* ptrarr, int n);
void fill_array(int* ptrarr, int n);
void print_array(const int* ptrarr, int n);
void copy_array(const int* src, int* dst, int n);

int main() {
    setlocale(LC_ALL, "Russian");
    srand((unsigned)time(NULL));

    int n;
    printf("Введите размер массива: ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        return -1;
    }

    int* base = (int*)malloc((size_t)n * sizeof(int));
    int* arr = (int*)malloc((size_t)n * sizeof(int));
    if (base == NULL || arr == NULL) {
        free(base);
        free(arr);
        return -1;
    }

    fill_array(base, n);

    printf("\nИсходный массив:\n");
    print_array(base, n);

    copy_array(base, arr, n);
    sort_bubble(arr, n);
    printf("\nПузырьковая сортировка:\n");
    print_array(arr, n);

    copy_array(base, arr, n);
    sort_kokteil(arr, n);
    printf("\nШейкерная сортировка:\n");
    print_array(arr, n);

    copy_array(base, arr, n);
    sort_select(arr, n);
    printf("\nСортировка простым выбором:\n");
    print_array(arr, n);

    copy_array(base, arr, n);
    sort_insert(arr, n);
    printf("\nСортировка вставками:\n");
    print_array(arr, n);

    free(base);
    free(arr);

    return 0;
}

void fill_array(int* ptrarr, int n) {
    for (int i = 0; i < n; i++) {
        ptrarr[i] = -50 + rand() % 101;
    }
}

void print_array(const int* ptrarr, int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", ptrarr[i]);
    }
    printf("\n");
}

void copy_array(const int* src, int* dst, int n) {
    for (int i = 0; i < n; i++) {
        dst[i] = src[i];
    }
}

void sort_bubble(int* ptrarr, int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (ptrarr[j] > ptrarr[j + 1]) {
                int temp = ptrarr[j];
                ptrarr[j] = ptrarr[j + 1];
                ptrarr[j + 1] = temp;
            }
        }
    }
}

void sort_kokteil(int* ptrarr, int n) {
    int left = 0;
    int right = n - 1;
    while (left < right) {
        for (int j = left; j < right; j++) {
            if (ptrarr[j] > ptrarr[j + 1]) {
                int temp = ptrarr[j];
                ptrarr[j] = ptrarr[j + 1];
                ptrarr[j + 1] = temp;
            }
        }
        right--;
        for (int j = right; j > left; j--) {
            if (ptrarr[j] < ptrarr[j - 1]) {
                int temp = ptrarr[j];
                ptrarr[j] = ptrarr[j - 1];
                ptrarr[j - 1] = temp;
            }
        }
        left++;
    }
}

void sort_select(int* ptrarr, int n) {
    for (int i = 0; i < n - 1; i++) {
        int imin = i;
        for (int j = i + 1; j < n; j++) {
            if (ptrarr[j] < ptrarr[imin]) {
                imin = j;
            }
        }
        int temp = ptrarr[i];
        ptrarr[i] = ptrarr[imin];
        ptrarr[imin] = temp;
    }
}

void sort_insert(int* ptrarr, int n) {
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