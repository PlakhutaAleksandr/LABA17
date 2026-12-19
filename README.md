# Домашнее задание к работе 17

## Условие задач

<img width="1170" height="550" alt="image" src="https://github.com/user-attachments/assets/acbb1442-c3b8-4bf7-b991-77dbb59f938a" />


## 1. Алгоритм и блок-схема.

### Алгоритм

1. **Начало**
2. **Инициализация:**
   - Настроить локаль (`setlocale(LC_ALL, "Russian")`) и генератор случайных чисел (`srand((unsigned)time(NULL))`).
   - Задать размеры массивов `sizes = {1000, 10000}`, число повторов `runs = {50, 10}`, названия и указатели на функции сортировки (`sort_shell`, `sort_quick`, `sort_merge`, `sort_qsort_lib`).
   - Вывести заголовок таблицы результатов.
3. **Цикл по размерам массивов (`s = 0..1`):**
   - Выделить динамический массив `base` размером `n` и заполнить его случайными числами (`full_array`).
   - Для каждого из 4 алгоритмов вызвать `measure_avg_time` (внутри на каждом прогоне копировать `base` в рабочий буфер `work`, замерять время через `clock()` и сортировать), найти минимальное время `min_time`.
   - Вывести строку таблицы: название, размер, среднее время (с) и относительную скорость `times[i] / min_time`.
   - Освободить память `base`.
4. **Конец**

### Блок-схема

<img width="724" height="2423" alt="Диаграмма без названия-Страница-10 drawio" src="https://github.com/user-attachments/assets/8c1b2453-5e27-411f-8ba0-6d23579d3f02" />


## 2. Реализация программы
```
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>

typedef void (*SortFunc)(int*, int);

int* full_array(int* ptrarr, int size);
void copy_array(const int* src, int* dst, int size);

void sort_shell(int* ptrarr, int n);
void sort_quick(int* ptrarr, int n);
void quick_sort_rec(int* ptrarr, int low, int high);
int partition(int* ptrarr, int low, int high);
void sort_merge(int* ptrarr, int n);
void merge_sort_rec(int* ptrarr, int* tmp, int left, int right);
void merge_arrays(int* ptrarr, int* tmp, int left, int mid, int right);
void sort_qsort_lib(int* ptrarr, int n);
int cmp_int(const void* a, const void* b);

double measure_avg_time(SortFunc sort_fn, const int* base, int size, int runs);

int main() {
    setlocale(LC_ALL, "Russian");
    srand((unsigned)time(NULL));

    const int sizes[2] = { 1000, 10000 };
    const int runs[2] = { 50, 10 };

    const char* names[4] = { "Шелла", "Хоара", "Слиянием", "qsort()" };
    SortFunc funcs[4] = { sort_shell, sort_quick, sort_merge, sort_qsort_lib };

    printf("%-12s %-8s %-14s %-14s\n", "Алгоритм", "Размер", "Время (с)", "Отн. скорость");
    printf("--------------------------------------------------\n");

    for (int s = 0; s < 2; s++) {
        int n = sizes[s];
        int* base = (int*)malloc((size_t)n * sizeof(int));
        if (base == NULL) {
            return -1;
        }

        full_array(base, n);

        double times[4];
        double min_time = 1e30;

        for (int i = 0; i < 4; i++) {
            times[i] = measure_avg_time(funcs[i], base, n, runs[s]);
            if (times[i] < min_time) {
                min_time = times[i];
            }
        }

        for (int i = 0; i < 4; i++) {
            double rel = (min_time > 0.0) ? (times[i] / min_time) : 1.0;
            printf("%-12s %-8d %-14.6f %-14.2f\n", names[i], n, times[i], rel);
        }

        free(base);
    }

    return 0;
}

int* full_array(int* ptrarr, int size) {
    for (int i = 0; i < size; i++) {
        ptrarr[i] = -50000 + rand() % 100001;
    }
    return ptrarr;
}

void copy_array(const int* src, int* dst, int size) {
    for (int i = 0; i < size; i++) {
        dst[i] = src[i];
    }
}

void sort_shell(int* ptrarr, int n) {
    for (int gap = n / 2; gap > 0; gap /= 2) {
        for (int i = gap; i < n; i++) {
            int temp = ptrarr[i];
            int j = i;
            while (j >= gap && ptrarr[j - gap] > temp) {
                ptrarr[j] = ptrarr[j - gap];
                j -= gap;
            }
            ptrarr[j] = temp;
        }
    }
}

int partition(int* ptrarr, int low, int high) {
    int pivot = ptrarr[low + (high - low) / 2];
    int i = low - 1;
    int j = high + 1;
    while (1) {
        do {
            i++;
        } while (ptrarr[i] < pivot);
        do {
            j--;
        } while (ptrarr[j] > pivot);
        if (i >= j) {
            return j;
        }
        int temp = ptrarr[i];
        ptrarr[i] = ptrarr[j];
        ptrarr[j] = temp;
    }
}

void quick_sort_rec(int* ptrarr, int low, int high) {
    if (low < high) {
        int p = partition(ptrarr, low, high);
        quick_sort_rec(ptrarr, low, p);
        quick_sort_rec(ptrarr, p + 1, high);
    }
}

void sort_quick(int* ptrarr, int n) {
    if (n > 1) {
        quick_sort_rec(ptrarr, 0, n - 1);
    }
}

void merge_arrays(int* ptrarr, int* tmp, int left, int mid, int right) {
    int i = left;
    int j = mid + 1;
    int k = left;

    while (i <= mid && j <= right) {
        if (ptrarr[i] <= ptrarr[j]) {
            tmp[k++] = ptrarr[i++];
        }
        else {
            tmp[k++] = ptrarr[j++];
        }
    }
    while (i <= mid) {
        tmp[k++] = ptrarr[i++];
    }
    while (j <= right) {
        tmp[k++] = ptrarr[j++];
    }
    for (int idx = left; idx <= right; idx++) {
        ptrarr[idx] = tmp[idx];
    }
}

void merge_sort_rec(int* ptrarr, int* tmp, int left, int right) {
    if (left >= right) {
        return;
    }
    int mid = left + (right - left) / 2;
    merge_sort_rec(ptrarr, tmp, left, mid);
    merge_sort_rec(ptrarr, tmp, mid + 1, right);
    merge_arrays(ptrarr, tmp, left, mid, right);
}

void sort_merge(int* ptrarr, int n) {
    if (n <= 1) {
        return;
    }
    int* tmp = (int*)malloc((size_t)n * sizeof(int));
    if (tmp == NULL) {
        return;
    }
    merge_sort_rec(ptrarr, tmp, 0, n - 1);
    free(tmp);
}

int cmp_int(const void* a, const void* b) {
    int x = *(const int*)a;
    int y = *(const int*)b;
    return (x > y) - (x < y);
}

void sort_qsort_lib(int* ptrarr, int n) {
    qsort(ptrarr, (size_t)n, sizeof(int), cmp_int);
}

double measure_avg_time(SortFunc sort_fn, const int* base, int size, int runs) {
    int* work = (int*)malloc((size_t)size * sizeof(int));
    if (work == NULL) {
        return 0.0;
    }

    double total_time = 0.0;
    for (int r = 0; r < runs; r++) {
        copy_array(base, work, size);
        clock_t t = clock();
        sort_fn(work, size);
        total_time += (clock() - t) * 1.0 / CLOCKS_PER_SEC;
    }

    free(work);
    return total_time / runs;
}
```

## 3. Результаты работы программы

<img width="970" height="374" alt="image" src="https://github.com/user-attachments/assets/7009274f-7dd8-4717-bc70-7b5c94ad7717" />


## 4. Информация о разработчике

Плахута Александр Андреевич, бТИИ-262
