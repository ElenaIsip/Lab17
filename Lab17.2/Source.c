#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Формирование массива (в данном случае - случайными числами)
int* full_array(int* ptrarr, int size) {
    for (int i = 0; i < size; i++) {
        ptrarr[i] = rand() % 10000; // Случайные числа от 0 до 9999
    }
    return ptrarr;
}

// Вывод (печать) массива
int put_array(int* ptrarr, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", ptrarr[i]);
    }
    printf("\n");
    return 0;
}

// Вспомогательная функция для копирования массива (чтобы каждый раз сортировать исходные данные)
void copy_array(const int* src, int* dst, int size) {
    for (int i = 0; i < size; i++) dst[i] = src[i];
}


void sort_bubble(int* ptrarr, int n) {
    for (int i = 0; i < n - 1; i++) {
        int swapped = 0;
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

void sort_kokteil(int* ptrarr, int n) {
    int left = 0, right = n - 1, swapped = 1;
    while (swapped) {
        swapped = 0;
        for (int i = left; i < right; i++) {
            if (ptrarr[i] > ptrarr[i + 1]) {
                int tmp = ptrarr[i]; ptrarr[i] = ptrarr[i + 1]; ptrarr[i + 1] = tmp; swapped = 1;
            }
        }
        right--;
        for (int i = right; i > left; i--) {
            if (ptrarr[i - 1] > ptrarr[i]) {
                int tmp = ptrarr[i - 1]; ptrarr[i - 1] = ptrarr[i]; ptrarr[i] = tmp; swapped = 1;
            }
        }
        left++;
    }
}

void sort_select(int* ptrarr, int n) {
    for (int i = 0; i < n - 1; i++) {
        int min_idx = i;
        for (int j = i + 1; j < n; j++) {
            if (ptrarr[j] < ptrarr[min_idx]) min_idx = j;
        }
        if (min_idx != i) {
            int tmp = ptrarr[i]; ptrarr[i] = ptrarr[min_idx]; ptrarr[min_idx] = tmp;
        }
    }
}

void sort_insert(int* ptrarr, int n) {
    for (int k = 1; k < n; k++) {
        int key = ptrarr[k];
        int j = k - 1;
        while (j >= 0 && ptrarr[j] > key) {
            ptrarr[j + 1] = ptrarr[j];
            j--;
        }
        ptrarr[j + 1] = key;
    }
}
// 1. Случайный массив (уже есть full_array)

// 2. Частично отсортированный массив (75% элементов на своих местах)
void gen_partial_sorted(int* arr, int size) {
    full_array(arr, size);
    sort_insert(arr, size); // Сначала полностью сортируем
    // Затем нарушаем порядок у 25% элементов
    int swaps = size / 4;
    for (int i = 0; i < swaps; i++) {
        int idx1 = rand() % size;
        int idx2 = rand() % size;
        int tmp = arr[idx1]; arr[idx1] = arr[idx2]; arr[idx2] = tmp;
    }
}

// 3. Обратно отсортированный массив (худший случай)
void gen_reverse_sorted(int* arr, int size) {
    full_array(arr, size);
    sort_insert(arr, size); // Сортируем по возрастанию
    // Переворачиваем
    for (int i = 0; i < size / 2; i++) {
        int tmp = arr[i];
        arr[i] = arr[size - 1 - i];
        arr[size - 1 - i] = tmp;
    }
}

// 4. Почти отсортированный массив (каждый элемент не дальше 5 позиций от своей)
void gen_almost_sorted(int* arr, int size) {
    full_array(arr, size);
    sort_insert(arr, size); // Сортируем
    // Локальные перемешивания (сдвиг на 1-5 позиций)
    for (int i = 0; i < size - 5; i += 5) {
        int shift = rand() % 5 + 1;
        if (i + shift < size) {
            int tmp = arr[i];
            arr[i] = arr[i + shift];
            arr[i + shift] = tmp;
        }
    }
}


int main(void) {
    srand((unsigned)time(NULL));

    int sizes[] = {100, 1000, 10000};
    int num_sizes = 3;
    
    // Названия типов данных и функций сортировки для красивых заголовков
    const char* data_names[] = {"Случайный", "Частично", "Обратный", "Почти сорт."};
    const char* sort_names[] = {"Пузырьковая", "Коктейльная", "Выбором", "Вставками"};

    printf("================================================================================\n");
    printf("| Алгоритм       | Размер | Тип данных      | Время (сек) | Кол-во запусков |\n");
    printf("================================================================================\n");

    for (int s = 0; s < num_sizes; s++) {
        int size = sizes[s];
        int runs = (size <= 1000) ? 50 : 10; 

        int* base_arr = (int*)malloc(size * sizeof(int));
        int* work_arr = (int*)malloc(size * sizeof(int));

        // Проходим по всем 4 типам данных
        for (int d = 0; d < 4; d++) {
            
            double total_times[4] = {0}; // Массив для суммирования времени 4-х сортировок
            
         
            for (int r = 0; r < runs; r++) {
                // Генерируем исходный массив в зависимости от типа
                switch(d) {
                    case 0: full_array(base_arr, size); break;
                    case 1: gen_partial_sorted(base_arr, size); break;
                    case 2: gen_reverse_sorted(base_arr, size); break;
                    case 3: gen_almost_sorted(base_arr, size); break;
                }

                // Замер для каждой сортировки
                for (int sort_idx = 0; sort_idx < 4; sort_idx++) {
                    copy_array(base_arr, work_arr, size); // Восстанавливаем массив
                    
                    clock_t t = clock();
                    switch(sort_idx) {
                        case 0: sort_bubble(work_arr, size); break;
                        case 1: sort_kokteil(work_arr, size); break;
                        case 2: sort_select(work_arr, size); break;
                        case 3: sort_insert(work_arr, size); break;
                    }
                    clock_t end = clock();
                    
                    // Накапливаем время
                    total_times[sort_idx] += (double)(end - t) / CLOCKS_PER_SEC;
                }
            }

            // Выводим усредненные результаты для текущего типа данных и размера
            for (int sort_idx = 0; sort_idx < 4; sort_idx++) {
                double avg_time = total_times[sort_idx] / runs;
                printf("| %-14s | %-6d | %-15s | %-11.6f | %-15d |\n", 
                       sort_names[sort_idx], size, data_names[d], avg_time, runs);
            }
            printf("--------------------------------------------------------------------------------\n");
        }
        
        free(base_arr);
        free(work_arr);
    }

    printf("\nЭксперимент завершен. Данные можно использовать для построения графиков.\n");
    return 0;
}
