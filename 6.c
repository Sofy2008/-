#include <stdio.h>
#include <stdlib.h>
#include <time.h>
// Пузырёк
void bubbleSort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

// Вставки
void insertionSort(int arr[], int n) {
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

void merge(int arr[], int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;
    int *L = (int*)malloc(n1 * sizeof(int));
    int *R = (int*)malloc(n2 * sizeof(int));

    for (int i = 0; i < n1; i++) L[i] = arr[left + i];
    for (int j = 0; j < n2; j++) R[j] = arr[mid + 1 + j];

    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) {
            arr[k] = L[i];
            i++;
        } else {
            arr[k] = R[j];
            j++;
        }
        k++;
    }
    while (i < n1) { arr[k] = L[i]; i++; k++; }
    while (j < n2) { arr[k] = R[j]; j++; k++; }
           free(L);
           free(R);
}

// Слияние
void mergeSort(int arr[], int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        mergeSort(arr, left, mid);
        mergeSort(arr, mid + 1, right);
        merge(arr, left, mid, right);
    }
}

void copyArray(int src[], int dst[], int n) {
    for (int i = 0; i < n; i++) {
        dst[i] = src[i];
    }
}

int main() {
    srand(time(NULL));

    int sizes[] = {10, 1000, 10000, 100000};
    int count = 4;

    printf("------------------------------------------------------------\n");
    printf("| Размер | Пузырек | Вставки | Слияние |\n");
    printf("------------------------------------------------------------\n");

    for (int k = 0; k < count; k++) {
        int n = sizes[k];

        int *original = (int*)malloc(n * sizeof(int));
        int *arr1 = (int*)malloc(n * sizeof(int));
        int *arr2 = (int*)malloc(n * sizeof(int));
        int *arr3 = (int*)malloc(n * sizeof(int));

        for (int i = 0; i < n; i++) {
            original[i] = rand() % 10000;
        }

        copyArray(original, arr1, n);
        copyArray(original, arr2, n);
        copyArray(original, arr3, n);

        // Пузырёк
        clock_t start = clock();
        bubbleSort(arr1, n);
        clock_t end = clock();
        double t1 = (double)(end - start) / CLOCKS_PER_SEC;

        // Вставки
        start = clock();
        insertionSort(arr2, n);
        end = clock();
        double t2 = (double)(end - start) / CLOCKS_PER_SEC;

        // Слияние
        start = clock();
        mergeSort(arr3, 0, n - 1);
        end = clock();
        double t3 = (double)(end - start) / CLOCKS_PER_SEC;

        printf("| %-6d | %-7.4f | %-7.4f | %-7.4f |\n", n, t1, t2, t3);

        free(original);
        free(arr1);
        free(arr2);
        free(arr3);
    }
    printf("------------------------------------------------------------\n");

    return 0;
}
