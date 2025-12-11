#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>


// 1. Сортировка выбором
void selectionSort(int arr[], int n) 
{
    int i, j, min_idx, temp;
    for (i = 0; i < n - 1; i++) {
        min_idx = i;
        for (j = i + 1; j < n; j++) {
            if (arr[j] < arr[min_idx])
                min_idx = j;
        }
        temp = arr[min_idx];
        arr[min_idx] = arr[i];
        arr[i] = temp;
    }
}

// 2. Пузырьковая сортировка
void bubbleSort(int arr[], int n) {
    int i, j, temp;
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

// 3. Коктельная сортировка (шейкерная)
void cocktailSort(int arr[], int n) {
    int swapped = 1;
    int start = 0;
    int end = n - 1;

    while (swapped) {
        swapped = 0;

        
        for (int i = start; i < end; i++) {
            if (arr[i] > arr[i + 1]) {
                int temp = arr[i];
                arr[i] = arr[i + 1];
                arr[i + 1] = temp;
                swapped = 1;
            }
        }

        if (!swapped) break;

        swapped = 0;
        end--;

        
        for (int i = end - 1; i >= start; i--) {
            if (arr[i] > arr[i + 1]) {
                int temp = arr[i];
                arr[i] = arr[i + 1];
                arr[i + 1] = temp;
                swapped = 1;
            }
        }
        start++;
    }
}

// 4. Сортировка вставками
void insertionSort(int arr[], int n) {
    int i, key, j;
    for (i = 1; i < n; i++) {
        key = arr[i];
        j = i - 1;

        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j = j - 1;
        }
        arr[j + 1] = key;
    }
}


void generateRandomArray(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        arr[i] = rand() % 10000;
    }
}


void copyArray(int source[], int dest[], int n) {
    for (int i = 0; i < n; i++) {
        dest[i] = source[i];
    }
}


void testSort(void (*sortFunc)(int[], int), int arr[], int n, const char* name) {
    setlocale(LC_ALL, "RUS");
    int* testArr = malloc(n * sizeof(int));
    copyArray(arr, testArr, n);

    clock_t start = clock();
    sortFunc(testArr, n);
    clock_t end = clock();

    double time_taken = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("%-15s: Время = %.6f секунд\n", name, time_taken);

    free(testArr);
}

int main() {
    setlocale(LC_ALL, "RUS");
    srand(time(NULL));

    int sizes[] = { 100, 1000, 10000 };
    int num_sizes = 3;

    printf("СРАВНЕНИЕ ПРОСТЫХ СОРТИРОВОК\n");
    printf("============================\n\n");

    for (int s = 0; s < num_sizes; s++) {
        int n = sizes[s];
        printf("РАЗМЕР МАССИВА: %d элементов\n", n);
        printf("--------------------------------\n");

        
        int* originalArr = malloc(n * sizeof(int));
        generateRandomArray(originalArr, n);

      
        testSort(selectionSort, originalArr, n, "Выбором");
        testSort(bubbleSort, originalArr, n, "Пузырьковая");
        testSort(cocktailSort, originalArr, n, "Коктельная");
        testSort(insertionSort, originalArr, n, "Вставками");

        free(originalArr);
        printf("\n");
    }

    return 0;
}