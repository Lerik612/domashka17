#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>
#include <time.h>

int* full_array(int* arr, int n)
{
    for (int i = 0; i < n; i++)
        arr[i] = rand() % 1000;          
    return arr;
}

int put_array(int* arr, int n)
{
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\n");
    return n;
}

void swap(int* x, int* y)
{
    int tmp = *x;
    *x = *y;
    *y = tmp;
}

// пузырьковая: большие числа "всплывают" в конец 
void sort_bubble(int* arr, int n)
{
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - 1 - i; j++)
            if (arr[j] > arr[j + 1])
                swap(&arr[j], &arr[j + 1]);
}

// шейкерная: пузырёк в обе стороны по очереди 
void sort_kokteil(int* arr, int n)
{
    int left = 0;
    int right = n - 1;

    while (left < right) {
        for (int i = left; i < right; i++)
            if (arr[i] > arr[i + 1])
                swap(&arr[i], &arr[i + 1]);
        right--;

        for (int i = right; i > left; i--)
            if (arr[i - 1] > arr[i])
                swap(&arr[i - 1], &arr[i]);
        left++;
    }
}

// выбором: ищем минимум и ставим на очередное место 
void sort_select(int* arr, int n)
{
    for (int i = 0; i < n - 1; i++) {
        int min = i;                     
        for (int j = i + 1; j < n; j++)
            if (arr[j] < arr[min])
                min = j;
        swap(&arr[i], &arr[min]);
    }
}

// вставками: каждое число ставим на своё место слева 
void sort_insert(int* arr, int n)
{
    for (int k = 1; k < n; k++) {
        int value = arr[k];
        int j = k - 1;
        while (j >= 0 && arr[j] > value) {
            arr[j + 1] = arr[j];         
            j--;
        }
        arr[j + 1] = value;
    }
}


// Сортируем копию массива repeats раз, возвращаем среднее время в секундах 
double measure(void (*sort)(int*, int), const int* source,
    int* copy, int n, int repeats)
{
    clock_t t = clock();
    for (int r = 0; r < repeats; r++) {
        memcpy(copy, source, n * sizeof(int));  
        sort(copy, n);
    }
    return (clock() - t) * 1.0 / CLOCKS_PER_SEC / repeats;
}

int main(void)
{
    setlocale(LC_ALL, ".UTF-8");
    srand((unsigned)time(NULL));

    /* проверка на маленьком массиве: все ли сортировки работают */
    void (*sorts[4])(int*, int) = { sort_bubble, sort_kokteil,
                                    sort_select, sort_insert };
    const char* names[4] = { "Пузырьковая", "Шейкерная",
                             "Выбором", "Вставками" };
    int test[10], test_copy[10];
    full_array(test, 10);
    printf("Исходный массив: ");
    put_array(test, 10);
    for (int s = 0; s < 4; s++) {
        memcpy(test_copy, test, sizeof(test));
        sorts[s](test_copy, 10);
        printf("%s: ", names[s]);
        put_array(test_copy, 10);
    }

    /* эксперимент */
    int sizes[3] = { 100, 1000, 10000 };
    int repeats[3] = { 10000, 100, 3 };  // маленькие массивы повторяем 

    for (int i = 0; i < 3; i++) {
        int n = sizes[i];
        int* source = (int*)malloc(n * sizeof(int));
        int* copy = (int*)malloc(n * sizeof(int));
        if (source == NULL || copy == NULL) {
            puts("error");
            free(source);
            free(copy);
            return 1;
        }
        full_array(source, n);

        printf("\nРазмер %d (время в секундах):\n", n);
        for (int s = 0; s < 4; s++) {
            double time_sec = measure(sorts[s], source, copy, n, repeats[i]);
            printf("%s: %.6f\n", names[s], time_sec);
        }

        free(source);
        free(copy);
    }
    return 0;
}