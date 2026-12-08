#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/* ---------- Вспомогательные функции ---------- */

void print_array(const int* arr, int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

/* Заполнение массива случайными числами */
void fill_random(int* arr, int n, int min, int max) {
    for (int i = 0; i < n; i++) {
        arr[i] = min + rand() % (max - min + 1);
    }
}

/* Копирование массива */
void copy_array(const int* src, int* dst, int n) {
    for (int i = 0; i < n; i++) dst[i] = src[i];
}

/* ---------- а) Пузырьковая сортировка ---------- */

void sort_bubble(int* ptrarr, int n) {
    for (int i = 0; i < n - 1; i++) {
        int swapped = 0;                 /* оптимизация: если обменов не было — массив отсортирован */
        for (int j = 0; j < n - 1 - i; j++) {
            if (ptrarr[j] > ptrarr[j + 1]) {
                int tmp = ptrarr[j];
                ptrarr[j] = ptrarr[j + 1];
                ptrarr[j + 1] = tmp;
                swapped = 1;
            }
        }
        if (!swapped) break;
    }
}

/* ---------- б) Шейкерная (коктейльная) сортировка ---------- */

void sort_kokteil(int* ptrarr, int n) {
    int left = 0;
    int right = n - 1;
    int swapped = 1;

    while (swapped) {
        swapped = 0;

        /* Проход слева-направо: "всплывает" максимум вправо */
        for (int i = left; i < right; i++) {
            if (ptrarr[i] > ptrarr[i + 1]) {
                int tmp = ptrarr[i];
                ptrarr[i] = ptrarr[i + 1];
                ptrarr[i + 1] = tmp;
                swapped = 1;
            }
        }
        right--;  /* правый элемент уже на месте */

        /* Проход справа-налево: "всплывает" минимум влево */
        for (int i = right; i > left; i--) {
            if (ptrarr[i - 1] > ptrarr[i]) {
                int tmp = ptrarr[i - 1];
                ptrarr[i - 1] = ptrarr[i];
                ptrarr[i] = tmp;
                swapped = 1;
            }
        }
        left++;   /* левый элемент уже на месте */
    }
}

/* ---------- в) Сортировка простым выбором ---------- */

void sort_select(int* ptrarr, int n) {
    for (int i = 0; i < n - 1; i++) {
        int min_idx = i;
        for (int j = i + 1; j < n; j++) {
            if (ptrarr[j] < ptrarr[min_idx]) {
                min_idx = j;
            }
        }
        if (min_idx != i) {
            int tmp = ptrarr[i];
            ptrarr[i] = ptrarr[min_idx];
            ptrarr[min_idx] = tmp;
        }
    }
}

/* ---------- г) Сортировка вставками ---------- */

void sort_insert(int* ptrarr, int n) {
    for (int k = 1; k < n; k++) {
        int key = ptrarr[k];             /* 2) запоминаем k-й элемент */
        int j = k - 1;
        /* 3) сдвигаем элементы, которые больше key */
        while (j >= 0 && ptrarr[j] > key) {
            ptrarr[j + 1] = ptrarr[j];
            j--;
        }
        ptrarr[j + 1] = key;             /* 4) ставим на место */
    }
}

/* ---------- main ---------- */

int main(void) {
    srand((unsigned)time(NULL));

    const int N = 10;
    int original[N];
    int work[N];

    fill_random(original, N, -50, 50);

    printf("Исходный массив:\n");
    print_array(original, N);
    printf("\n");

    /* а) пузырьковая */
    copy_array(original, work, N);
    sort_bubble(work, N);
    printf("Пузырьковая сортировка:        ");
    print_array(work, N);

    /* б) шейкерная */
    copy_array(original, work, N);
    sort_kokteil(work, N);
    printf("Шейкерная сортировка:          ");
    print_array(work, N);

    /* в) простой выбор */
    copy_array(original, work, N);
    sort_select(work, N);
    printf("Сортировка простым выбором:    ");
    print_array(work, N);

    /* г) вставками */
    copy_array(original, work, N);
    sort_insert(work, N);
    printf("Сортировка вставками:          ");
    print_array(work, N);

    return 0;
}
