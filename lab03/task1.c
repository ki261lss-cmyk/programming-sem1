/*
 * Лабораторна робота №3, Завдання 1
 * Варіант 15
 * Пошук довжини найдовшої неперервної послідовності однакових чисел підряд
 */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 15

int main(void) {
    int arr[SIZE];

    srand((unsigned int)time(NULL));

    printf("Згенерований масив (%d елементів):\n", SIZE);
    for (int i = 0; i < SIZE; i++) {
        arr[i] = (rand() % 101) - 50; /* діапазон [-50; 50] */
        printf("%4d", arr[i]);
    }
    printf("\n\n");

    int max_len = 1;
    int cur_len = 1;
    int best_val = arr[0];

    for (int i = 1; i < SIZE; i++) {
        if (arr[i] == arr[i - 1]) {
            cur_len++;
            if (cur_len > max_len) {
                max_len = cur_len;
                best_val = arr[i];
            }
        } else {
            cur_len = 1;
        }
    }

    printf("Максимальна довжина послідовності однакових чисел: %d\n", max_len);
    printf("Елемент, що утворює цю послідовність: %d\n", best_val);

    return 0;
}