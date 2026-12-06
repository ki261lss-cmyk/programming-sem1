/*
 * Лабораторна робота №3, Завдання 2
 * Варіант 15
 * Кеш-дружня обробка 2D-матриць (Row-Major Order)
 */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 5

void print_matrix(int mat[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%6d", mat[i][j]);
        }
        printf("\n");
    }
}

int main(void) {
    int matrix[N][N];

    srand((unsigned int)time(NULL));

    /* Заповнення матриці у порядку Row-Major Order (i-рядки, j-стовпці) */
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            matrix[i][j] = (rand() % 101) - 50;
        }
    }

    printf("Вихідна матриця (%dx%d):\n", N, N);
    print_matrix(matrix);

    /* Перетворення на верхньотрикутну: елементи під головною діагоналлю (i > j) -> 0 */
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (i > j) {
                matrix[i][j] = 0;
            }
        }
    }

    printf("\nВерхньотрикутна матриця після перетворення:\n");
    print_matrix(matrix);

    return 0;
}