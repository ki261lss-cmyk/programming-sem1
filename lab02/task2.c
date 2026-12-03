/*
 * Лабораторна робота №2, Завдання 2
 * Варіант 15
 * Наближене обчислення функцій степеневим рядом
 * Члени ряду  b_0, b_1, b_n
 *   b_0 = 1
 *   b_1 = -X^2
 *   b_n =(n >= 1)
 * Рекурентне співвідношення для n >= 2 :
 *  b_n / b_{n-1} = -4*X^2 / ((2n)*(2n-1))
 *  b_n = b_{n-1} * ( -4*X^2 / ((2n)*(2n-1)) ),  n >= 2.
 * Перші два члени (b_0, b_1) є базовими, з них запускається формула
 */

#include <stdio.h>
#include <math.h>

#define MAX_ITER 100000

int main(void)
{
    double X, eps;

    printf("Enter the argument value X: ");
    if (scanf("%lf", &X) != 1) {
        fprintf(stderr, "Input error of X.\n");
        return 1;
    }

    printf("Enter the desired accuracy eps (for example, 1e-5): ");
    if (scanf("%lf", &eps) != 1) {
        fprintf(stderr, "Input error of eps.\n");
        return 1;
    }

    if (eps <= 0.0) {
        fprintf(stderr, "Error: the accuracy eps must be positive.\n");
        return 1;
    }


    double b = 1.0;        /* b_0 = 1 */
    double sum = b;
    long n = 0;
    int converged = (fabs(b) < eps); 

    if (!converged) {
        n = 1;
        b = -X * X;        /* b_1 = -X^2, базовий член */
        sum += b;
        converged = (fabs(b) < eps);
    }

    while (!converged && n < MAX_ITER) {
        n++;
        double denom = (2.0 * n) * (2.0 * n - 1.0);
        b = b * (-4.0 * X * X) / denom;   /* рекурентне обчислення b_n */
        sum += b;

        if (fabs(b) < eps) {
            converged = 1;
        }
    }

    if (!converged) {
        printf("\n Warning, the desired accuracy was not achieved within %d iterations. "
               "The accuracy might be too high.\n", MAX_ITER);
    }

    double c = cos(X);
    double exact = c * c;              /*  cos^2(X) через math.h */
    double abs_error = fabs(sum - exact);

    printf("\n--- calculation results cos^2(X) ---\n");
    printf("X                      = %12.6lf\n", X);
    printf("Desired accuracy eps    = %12.2e\n", eps);
    printf("Calculated sum         = %12.8lf\n", sum);
    printf("Exact value cos^2      = %12.8lf\n", exact);
    printf("Absolute error         = %12.2e\n", abs_error);
    printf("Number of iterations     = %ld\n", n);

    return 0;
}