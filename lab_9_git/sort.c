#include <stdio.h>

#define N 4


void bubble_sort(int size, int arr[size]) {
    // Сортирует массив целых чисел методом "Сортировки Пузырьком"

    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int tmp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = tmp;
            }
        }
    }
}

int main() {
    int arr[N] = {4, 2, -11, 0};

    printf("Массив до сортировки:\n");
    for (int i = 0; i < N; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");


    bubble_sort(N, arr);

    printf("Массив после сортировки:\n");
    for (int i = 0; i < N; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}