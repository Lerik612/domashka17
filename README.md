# Домашнее задание к работе 17
## 1. Условие задачи
Проведите вычислительный эксперимент по одному из вариантов
(пример протокола):
сравнение простых сортировок (выбором, пузырьковая, коктейльная, вставками)
для различных размеров выборок 100, 1000, 10000 значений.
Выбран вариант 1. Дополнительно правильность каждой сортировки проверяется
на небольшом массиве из 10 элементов.
## 2. Алгоритм
Настроить локаль, генератор случайных чисел и (в Windows) кодировку консоли.
Задать массив указателей на четыре функции сортировки и массив их названий.
Проверка на маленьком массиве: заполнить test из 10 элементов, вывести его;
для каждой сортировки скопировать test в test_copy, отсортировать копию
и вывести результат.
Задать размеры выборок sizes = {100, 1000, 10000} и количество повторов
repeats = {10000, 100, 3}. Маленькие массивы сортируются чаще, чтобы
суммарное время измерения было заметным для clock().
Для каждого размера:
выделить память под исходный массив source и рабочую копию copy;
заполнить source случайными числами от 0 до 999;
для каждой из четырёх сортировок вызвать measure, вывести название
и среднее время;
освободить память.
Функция measure засекает clock(), repeats раз копирует source в copy
и сортирует копию, после чего возвращает среднее время одной сортировки.
Копирование входит в измеряемое время, но выполняется для всех сортировок
одинаково, поэтому не мешает их сравнению. При ошибке выделения памяти
программа выводит error и завершается.
## 3. Блок-схема и код
![Блок-схема](https://github.com/Lerik612/domashka17/blob/master/block-schema.png)
```c
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>
#include <time.h>

#ifdef _WIN32
#include <windows.h>
#endif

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


// Сортирует копию массива repeats раз, возвращает среднее время в секундах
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
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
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
```

## 4. Пример работы программы
Конкретные числа и время зависят от запуска и компьютера; важны не абсолютные
значения времени, а их соотношение для разных сортировок.
Исходный массив: 196 735 595 887 879 77 767 413 795 678 
Пузырьковая: 77 196 413 595 678 735 767 795 879 887 
Шейкерная: 77 196 413 595 678 735 767 795 879 887 
Выбором: 77 196 413 595 678 735 767 795 879 887 
Вставками: 77 196 413 595 678 735 767 795 879 887 

Размер 100 (время в секундах):
Пузырьковая: 0,000009
Шейкерная: 0,000009
Выбором: 0,000005
Вставками: 0,000003

Размер 1000 (время в секундах):
Пузырьковая: 0,001000
Шейкерная: 0,000940
Выбором: 0,000520
Вставками: 0,000300

Размер 10000 (время в секундах):
Пузырьковая: 0,094667
Шейкерная: 0,095000
Выбором: 0,044000
Вставками: 0,028000

## 5. Информация о разработчике
Баженова Валерия Андреевна 6ТИИ-261 1 ПОДГРУППА
