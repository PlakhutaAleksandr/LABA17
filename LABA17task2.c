#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>

typedef enum {
    DATA_RANDOM = 0,
    DATA_PARTIAL = 1,
    DATA_REVERSE = 2,
    DATA_NEARLY = 3
} DataType;

typedef void (*SortFunc)(int*, int);

int* full_array(int* ptrarr, int size);
int put_array(int* ptrarr, int size);
void copy_array(const int* src, int* dst, int size);
void generate_data(int* ptrarr, int size, DataType type);

void sort_bubble(int* ptrarr, int n);
void sort_kokteil(int* ptrarr, int n);
void sort_select(int* ptrarr, int n);
void sort_insert(int* ptrarr, int n);

const char* type_name(DataType type);
double measure_avg_time(SortFunc sort_fn, const int* base, int size, int runs);

int main() {
    setlocale(LC_ALL, "Russian");
    srand((unsigned)time(NULL));

    const int sizes[3] = { 100, 1000, 10000 };
    const int runs_count[3] = { 50, 50, 10 };

    const char* algo_names[4] = {
        "Выбором",
        "Пузырьковая",
        "Коктельная",
        "Вставками"
    };
    SortFunc algos[4] = {
        sort_select,
        sort_bubble,
        sort_kokteil,
        sort_insert
    };

    printf("%-14s %-8s %-24s %-14s %-16s\n",
        "Алгоритм", "Размер", "Тип данных", "Время (с)", "Отн. скорость");
    printf("--------------------------------------------------------------------------------\n");

    for (int s = 0; s < 3; s++) {
        int size = sizes[s];
        int runs = runs_count[s];

        int* base = (int*)malloc((size_t)size * sizeof(int));
        if (base == NULL) {
            return -1;
        }

        for (int t = 0; t < 4; t++) {
            DataType dtype = (DataType)t;
            generate_data(base, size, dtype);

            double times[4];
            double min_time = 1e30;

            for (int a = 0; a < 4; a++) {
                times[a] = measure_avg_time(algos[a], base, size, runs);
                if (times[a] < min_time) {
                    min_time = times[a];
                }
            }

            for (int a = 0; a < 4; a++) {
                double rel = (min_time > 0.0) ? (times[a] / min_time) : 1.0;
                printf("%-14s %-8d %-24s %-14.6f %-16.2f\n",
                    algo_names[a], size, type_name(dtype), times[a], rel);
            }
        }

        free(base);
    }

    return 0;
}

int* full_array(int* ptrarr, int size) {
    for (int i = 0; i < size; i++) {
        ptrarr[i] = -5000 + rand() % 10001;
    }
    return ptrarr;
}

int put_array(int* ptrarr, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", ptrarr[i]);
    }
    printf("\n");
    return size;
}

void copy_array(const int* src, int* dst, int size) {
    for (int i = 0; i < size; i++) {
        dst[i] = src[i];
    }
}

void sort_bubble(int* ptrarr, int n) {
    for (int i = 0; i < n - 1; i++) {
        int swapped = 0;
        for (int j = 0; j < n - 1 - i; j++) {
            if (ptrarr[j] > ptrarr[j + 1]) {
                int temp = ptrarr[j];
                ptrarr[j] = ptrarr[j + 1];
                ptrarr[j + 1] = temp;
                swapped = 1;
            }
        }
        if (!swapped) {
            break;
        }
    }
}

void sort_kokteil(int* ptrarr, int n) {
    int left = 0;
    int right = n - 1;
    while (left < right) {
        int swapped = 0;
        for (int j = left; j < right; j++) {
            if (ptrarr[j] > ptrarr[j + 1]) {
                int temp = ptrarr[j];
                ptrarr[j] = ptrarr[j + 1];
                ptrarr[j + 1] = temp;
                swapped = 1;
            }
        }
        right--;
        if (!swapped) {
            break;
        }
        swapped = 0;
        for (int j = right; j > left; j--) {
            if (ptrarr[j] < ptrarr[j - 1]) {
                int temp = ptrarr[j];
                ptrarr[j] = ptrarr[j - 1];
                ptrarr[j - 1] = temp;
                swapped = 1;
            }
        }
        left++;
        if (!swapped) {
            break;
        }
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
        if (imin != i) {
            int temp = ptrarr[i];
            ptrarr[i] = ptrarr[imin];
            ptrarr[imin] = temp;
        }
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

void generate_data(int* ptrarr, int size, DataType type) {
    if (type == DATA_RANDOM) {
        full_array(ptrarr, size);
        return;
    }

    for (int i = 0; i < size; i++) {
        ptrarr[i] = i * 2;
    }

    if (type == DATA_REVERSE) {
        for (int i = 0; i < size / 2; i++) {
            int temp = ptrarr[i];
            ptrarr[i] = ptrarr[size - 1 - i];
            ptrarr[size - 1 - i] = temp;
        }
    }
    else if (type == DATA_PARTIAL) {
        int shuffle_count = size / 4;
        for (int k = 0; k < shuffle_count; k++) {
            int i = rand() % size;
            int j = rand() % size;
            int temp = ptrarr[i];
            ptrarr[i] = ptrarr[j];
            ptrarr[j] = temp;
        }
    }
    else if (type == DATA_NEARLY) {
        for (int i = 0; i < size; i++) {
            int offset = -5 + rand() % 11;
            int j = i + offset;
            if (j < 0) j = 0;
            if (j >= size) j = size - 1;
            int temp = ptrarr[i];
            ptrarr[i] = ptrarr[j];
            ptrarr[j] = temp;
        }
    }
}

const char* type_name(DataType type) {
    switch (type) {
    case DATA_RANDOM:  return "Случайный";
    case DATA_PARTIAL: return "Частично отсортир.";
    case DATA_REVERSE: return "Обратно отсортир.";
    case DATA_NEARLY:  return "Почти отсортир.";
    default:           return "";
    }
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
        double elapsed = (clock() - t) * 1.0 / CLOCKS_PER_SEC;
        total_time += elapsed;
    }

    free(work);
    return total_time / runs;
}
