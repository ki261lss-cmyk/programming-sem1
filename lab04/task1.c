/*
 * Лабораторна робота №4, Завдання 1
 * Варіант 15
 * Функціональна декомпозиція та збереження стану
 */
#include <stdio.h>
#include <float.h>

/* Прототипи функцій */
double calc_parallel_resistance(double r1, double r2);
double track_min_resistance(double current_r);

int main(void) {
    int count = 0;

    printf(" Розрахунок паралельного з'єднання резисторів \n");
    printf("Введіть кількість пар резисторів для розрахунку: ");
    if (scanf("%d", &count) != 1 || count <= 0) {
        fprintf(stderr, "Помилка: кількість пар має бути додатним цілим числом.\n");
        return 1;
    }

    for (int i = 1; i <= count; i++) {
        double r1 = 0.0, r2 = 0.0;
        printf("\nПара #%d — введіть R1 та R2 (Ом, > 0): ", i);
        if (scanf("%lf %lf", &r1, &r2) != 2 || r1 <= 0.0 || r2 <= 0.0) {
            fprintf(stderr, "Помилка: опори мають бути додатними числами.\n");
            return 1;
        }

        double r_eq = calc_parallel_resistance(r1, r2);
        double min_r = track_min_resistance(r_eq);

        printf("Еквівалентний опір R_екв         : %.4f Ом\n", r_eq);
        printf("Мінімальний опір за сесію (min) : %.4f Ом\n", min_r);
    }

    return 0;
}

/* Функція приймає аргументи за значенням (Pass-by-Value) */
double calc_parallel_resistance(double r1, double r2) {
    return (r1 * r2) / (r1 + r2);
}

/* Допоміжна функція зі статичною змінною стану */
double track_min_resistance(double current_r) {
    static double min_resistance = DBL_MAX;

    if (current_r < min_resistance) {
        min_resistance = current_r;
    }

    return min_resistance;
}