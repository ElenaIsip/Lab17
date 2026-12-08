#include <stdio.h>
#include <stdlib.h>
#include <time.h>



void copy_array(const int* src, int* dst, int size) {
    for (int i = 0; i < size; i++) dst[i] = src[i];
}

// Генерация случайного массива
void full_array(int* ptrarr, int size) {
    for (int i = 0; i < size; i++) {
        ptrarr[i] = rand() % 100000; // диапазон до 100k
    }
}



void sort_bubble(int* arr, int n) {
    for (int i = 0; i < n - 1; i++) {
        int swapped = 0;
        for (int j = 0; j < n - 1 - i; j++) {
            if (arr[j] > arr[j + 1]) {
                int tmp = arr[j]; arr[j] = arr[j + 1]; arr[j + 1] = tmp;
                swapped = 1;
            }
        }
        if (!swapped) break;
    }
}

void sort_kokteil(int* arr, int n) {
    int left = 0, right = n - 1, swapped = 1;
    while (swapped) {
        swapped = 0;
        for (int i = left; i < right; i++) {
            if (arr[i] > arr[i + 1]) {
                int tmp = arr[i]; arr[i] = arr[i + 1]; arr[i + 1] = tmp; swapped = 1;
            }
        }
        right--;
        for (int i = right; i > left; i--) {
            if (arr[i - 1] > arr[i]) {
                int tmp = arr[i - 1]; arr[i - 1] = arr[i]; arr[i] = tmp; swapped = 1;
            }
        }
        left++;
    }
}

void sort_select(int* arr, int n) {
    for (int i = 0; i < n - 1; i++) {
        int min_idx = i;
        for (int j = i + 1; j < n; j++) {
            if (arr[j] < arr[min_idx]) min_idx = j;
        }
        if (min_idx != i) {
            int tmp = arr[i]; arr[i] = arr[min_idx]; arr[min_idx] = tmp;
        }
    }
}

void sort_insert(int* arr, int n) {
    for (int k = 1; k < n; k++) {
        int key = arr[k];
        int j = k - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}



// 1. Классическая последовательность Шелла (N/2, N/4, ... 1)
void shell_original(int* arr, int n) {
    for (int gap = n / 2; gap > 0; gap /= 2) {
        for (int i = gap; i < n; i++) {
            int temp = arr[i];
            int j;
            for (j = i; j >= gap && arr[j - gap] > temp; j -= gap) {
                arr[j] = arr[j - gap];
            }
            arr[j] = temp;
        }
    }
}

// 2. Последовательность Хиббарда (1, 3, 7, 15 ... 2^k - 1)
void shell_hibbard(int* arr, int n) {
    int gaps[30], k = 0;
    // Генерируем шаги
    for (int h = 1; h < n; h = h * 2 + 1) gaps[k++] = h;
    // Идем в обратном порядке (от большого к малому)
    for (int g = k - 1; g >= 0; g--) {
        int gap = gaps[g];
        for (int i = gap; i < n; i++) {
            int temp = arr[i];
            int j;
            for (j = i; j >= gap && arr[j - gap] > temp; j -= gap) {
                arr[j] = arr[j - gap];
            }
            arr[j] = temp;
        }
    }
}

// 3. Последовательность Седжвика (1, 5, 19, 41, 109, 209, 505, 929, 2161, 3905...)
void shell_sedgewick(int* arr, int n) {
    int gaps[50], k = 0;
    int i = 0;
    while (1) {
        int h;
        if (i % 2 == 0) h = 9 * ((1 << i) - (1 << (i/2))) + 1; // Упрощенная формула, вернее: 4^(i+1) - 6*2^(i+1) + 1 или 4^(i) - 3*2^(i) + 1... 
        // Воспользуемся более простой эмпирической генерацией Седжвика
        if (i == 0) h = 1;
        else if (i == 1) h = 5;
        else {
            // Для простоты используем массив из википедии
            static const int sedg[] = {1, 5, 19, 41, 109, 209, 505, 929, 2161, 3905, 8929, 16001, 36289};
            h = sedg[i];
        }
        if (h >= n) break;
        gaps[k++] = h;
        i++;
    }
    for (int g = k - 1; g >= 0; g--) {
        int gap = gaps[g];
        for (int i = gap; i < n; i++) {
            int temp = arr[i];
            int j;
            for (j = i; j >= gap && arr[j - gap] > temp; j -= gap) {
                arr[j] = arr[j - gap];
            }
            arr[j] = temp;
        }
    }
}

// 4. Последовательность Пратта (2^p * 3^q)
void shell_pratt(int* arr, int n) {
    int gaps[200], k = 0;
    for (int p = 0; (1 << p) < n; p++) { // степени двойки
        for (int q = 1; (1 << p) * q < n; q *= 3) { // степени тройки
            gaps[k++] = (1 << p) * q;
        }
    }
    // Сортируем шаги по убыванию (простая пузырьковая для массива шагов, т.к. их мало)
    for (int i = 0; i < k - 1; i++) {
        for (int j = 0; j < k - 1 - i; j++) {
            if (gaps[j] < gaps[j + 1]) {
                int tmp = gaps[j]; gaps[j] = gaps[j + 1]; gaps[j + 1] = tmp;
            }
        }
    }
    for (int g = 0; g < k; g++) {
        int gap = gaps[g];
        for (int i = gap; i < n; i++) {
            int temp = arr[i];
            int j;
            for (j = i; j >= gap && arr[j - gap] > temp; j -= gap) {
                arr[j] = arr[j - gap];
            }
            arr[j] = temp;
        }
    }
}

// 5. Эмпирическая последовательность Марцина Циура (1, 4, 10, 23, 57, 132, 301, 701, 1750)
void shell_ciura(int* arr, int n) {
    static const int ciura[] = {1, 4, 10, 23, 57, 132, 301, 701, 1750};
    int k = 9;
    for (int g = k - 1; g >= 0; g--) {
        int gap = ciura[g];
        if (gap >= n) continue;
        for (int i = gap; i < n; i++) {
            int temp = arr[i];
            int j;
            for (j = i; j >= gap && arr[j - gap] > temp; j -= gap) {
                arr[j] = arr[j - gap];
            }
            arr[j] = temp;
        }
    }
}

// 6. Последовательность Фибоначчи
void shell_fibonacci(int* arr, int n) {
    int gaps[50], k = 0;
    int f1 = 1, f2 = 1;
    while (f1 < n) {
        gaps[k++] = f1;
        int next = f1 + f2;
        f1 = f2;
        f2 = next;
    }
    for (int g = k - 1; g >= 0; g--) {
        int gap = gaps[g];
        for (int i = gap; i < n; i++) {
            int temp = arr[i];
            int j;
            for (j = i; j >= gap && arr[j - gap] > temp; j -= gap) {
                arr[j] = arr[j - gap];
            }
            arr[j] = temp;
        }
    }
}


int main(void) {
    srand((unsigned)time(NULL));

    // ---------------- ВАРИАНТ 1 ----------------
    printf("=== ВАРИАНТ 1: Сравнение простых сортировок ===\n");
    int sizes_v1[] = {100, 1000, 10000};
    
    printf("| Размер | Пузырьковая | Коктейльная | Выбором | Вставками |\n");
    printf("|--------|-------------|-------------|---------|-----------|\n");

    for (int s = 0; s < 3; s++) {
        int size = sizes_v1[s];
        int runs = (size == 10000) ? 10 : 50; // 10 запусков для 10000, 50 для остальных
        
        double total_b = 0, total_k = 0, total_s = 0, total_i = 0;
        int* base_arr = (int*)malloc(size * sizeof(int));
        int* work_arr = (int*)malloc(size * sizeof(int));

        for (int r = 0; r < runs; r++) {
            full_array(base_arr, size);
            clock_t t;

            copy_array(base_arr, work_arr, size);
            t = clock(); sort_bubble(work_arr, size); total_b += (double)(clock() - t) / CLOCKS_PER_SEC;

            copy_array(base_arr, work_arr, size);
            t = clock(); sort_kokteil(work_arr, size); total_k += (double)(clock() - t) / CLOCKS_PER_SEC;

            copy_array(base_arr, work_arr, size);
            t = clock(); sort_select(work_arr, size); total_s += (double)(clock() - t) / CLOCKS_PER_SEC;

            copy_array(base_arr, work_arr, size);
            t = clock(); sort_insert(work_arr, size); total_i += (double)(clock() - t) / CLOCKS_PER_SEC;
        }

        printf("| %-6d | %-11.6f | %-11.6f | %-7.6f | %-9.6f |\n", 
               size, total_b/runs, total_k/runs, total_s/runs, total_i/runs);
        
        free(base_arr);
        free(work_arr);
    }

    // ---------------- ВАРИАНТ 4 ----------------
    printf("\n=== ВАРИАНТ 4: Влияние выбора шага на сортировку Шелла ===\n");
    int size_v4 = 10000; // Фиксированный размер
    int runs_v4 = 20;
    
    printf("Размер массива: %d, количество запусков: %d\n\n", size_v4, runs_v4);
    printf("| Метод шага           | Среднее время (сек) |\n");
    printf("|----------------------|---------------------|\n");

    double t_shell = 0, t_hibbard = 0, t_sedgewick = 0, t_pratt = 0, t_ciura = 0, t_fib = 0;
    int* base_arr = (int*)malloc(size_v4 * sizeof(int));
    int* work_arr = (int*)malloc(size_v4 * sizeof(int));

    for (int r = 0; r < runs_v4; r++) {
        full_array(base_arr, size_v4);
        clock_t t;

        copy_array(base_arr, work_arr, size_v4);
        t = clock(); shell_original(work_arr, size_v4); t_shell += (double)(clock() - t) / CLOCKS_PER_SEC;

        copy_array(base_arr, work_arr, size_v4);
        t = clock(); shell_hibbard(work_arr, size_v4); t_hibbard += (double)(clock() - t) / CLOCKS_PER_SEC;

        copy_array(base_arr, work_arr, size_v4);
        t = clock(); shell_sedgewick(work_arr, size_v4); t_sedgewick += (double)(clock() - t) / CLOCKS_PER_SEC;

        copy_array(base_arr, work_arr, size_v4);
        t = clock(); shell_pratt(work_arr, size_v4); t_pratt += (double)(clock() - t) / CLOCKS_PER_SEC;

        copy_array(base_arr, work_arr, size_v4);
        t = clock(); shell_ciura(work_arr, size_v4); t_ciura += (double)(clock() - t) / CLOCKS_PER_SEC;

        copy_array(base_arr, work_arr, size_v4);
        t = clock(); shell_fibonacci(work_arr, size_v4); t_fib += (double)(clock() - t) / CLOCKS_PER_SEC;
    }

    printf("| Шелл (N/2)           | %-19.6f |\n", t_shell / runs_v4);
    printf("| Хиббард              | %-19.6f |\n", t_hibbard / runs_v4);
    printf("| Седжвик              | %-19.6f |\n", t_sedgewick / runs_v4);
    printf("| Пратт                | %-19.6f |\n", t_pratt / runs_v4);
    printf("| Циура                | %-19.6f |\n", t_ciura / runs_v4);
    printf("| Фибоначчи            | %-19.6f |\n", t_fib / runs_v4);

    free(base_arr);
    free(work_arr);

    return 0;
}
