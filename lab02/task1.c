/*
 * Лабораторна робота №2, Завдання 1
 * Варіант 15
 * Табулювання кусочно-неперервної функції
 */

#include <stdio.h>
#include <math.h>

int main(void)
{
    double Xstart, Xend, dX;

    printf("Enter the beginning of the segment Xstart: ");
    if (scanf("%lf", &Xstart) != 1) {
        fprintf(stderr, "Input error of Xstart.\n");
        return 1;
    }

    printf("Enter the end of the segment Xend : ");
    if (scanf("%lf", &Xend) != 1) {
        fprintf(stderr, "Input error of Xend.\n");
        return 1;
    }

    printf("Enter tab step dX: ");
    if (scanf("%lf", &dX) != 1) {
        fprintf(stderr, "Input error of dX.\n");
        return 1;
    }

    if (Xstart >= Xend) {
        fprintf(stderr, "Error: Xstart must be less than Xend.\n");
        return 1;
    }
    if (dX <= 0.0) {
        fprintf(stderr, "Error:  dX must be plus.\n");
        return 1;
    }

    printf("\n%10s | %12s\n", "X", "Y(X)");
    printf("-------------------------\n");

    const double eps = 1e-9; /* захист від похибок округлення  */

    for (double X = Xstart; X <= Xend + eps; X += dX) {
        double Y;
        int undefined = 0;

        if (X <= 0.0) {
            Y = 2.0 * X;
        } else if (X <= 3.0) {
            double denom = X + 1.0;
            if (fabs(denom) < 1e-12) {   /* захист відд ілення на нуль */
                undefined = 1;
                Y = 0.0;
            } else {
                Y = 1.0 / denom;
            }
        } else {
            double arg = X - 3.0;
            if (arg < 0.0) {             /* захист від кореня з від'ємого числа */
                undefined = 1;
                Y = 0.0;
            } else {
                Y = sqrt(arg);
            }
        }

        if (!undefined && !isfinite(Y)) {
            undefined = 1;
        }

        if (undefined) {
            printf("%10.2lf | %12s\n", X, "[Undefined]");
        } else {
            printf("%10.2lf | %12.4lf\n", X, Y);
        }
    }

    return 0;
}