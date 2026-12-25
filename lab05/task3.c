/*
 * Лабораторна робота №5, Завдання 3
 * Варіант 15
 * Обробка масиву через адресну арифметику
 */
#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <time.h>

#define ARRAY_SIZE 12

void fill_array_ptr(int *start_ptr, size_t len);
void print_array_ptr(const int *start_ptr, size_t len);
ptrdiff_t find_min_adjacent_diff(const int *start_ptr, size_t len, int *min_diff_out);

int main(void) {
    int buffer[ARRAY_SIZE];
    int *base_ptr = buffer;

    srand((unsigned int)time(NULL));

    fill_array_ptr(base_ptr, ARRAY_SIZE);

    printf(" Адресна арифметика без індексації [] \n");
    printf("Згенерований буфер (%d елементів):\n", ARRAY_SIZE);
    print_array_ptr(base_ptr, ARRAY_SIZE);

    int min_diff = 0;
    ptrdiff_t best_offset = find_min_adjacent_diff(base_ptr, ARRAY_SIZE, &min_diff);

    if (best_offset < 0) {
        fprintf(stderr, "Помилка: некоректні параметри буфера.\n");
        return 1;
    }

    const int *first_elem_ptr  = base_ptr + best_offset;
    const int *second_elem_ptr = base_ptr + best_offset + 1;

    printf("\nПара сусідніх елементів із мінімальною абсолютною різницею:\n");
    printf("Індекси елементів (ptrdiff_t) : [%td] та [%td]\n", best_offset, best_offset + 1);
    printf("Значення елементів            : %d та %d\n", *first_elem_ptr, *second_elem_ptr);
    printf("Фізичні адреси у пам'яті      : %p та %p\n",
           (const void *)first_elem_ptr, (const void *)second_elem_ptr);
    printf("Мінімальна абсолютна різниця  : %d\n", min_diff);

    return 0;
}

void fill_array_ptr(int *start_ptr, size_t len) {
    if (start_ptr == NULL) {
        return;
    }
    const int *end_ptr = start_ptr + len;
    for (int *ptr = start_ptr; ptr < end_ptr; ptr++) {
        *ptr = (rand() % 101) - 50;
    }
}

void print_array_ptr(const int *start_ptr, size_t len) {
    if (start_ptr == NULL) {
        return;
    }
    for (size_t i = 0; i < len; i++) {
        printf("%4d", *(start_ptr + i));
    }
    printf("\n");
}

ptrdiff_t find_min_adjacent_diff(const int *start_ptr, size_t len, int *min_diff_out) {
    if (start_ptr == NULL || min_diff_out == NULL || len < 2) {
        return -1;
    }

    const int *end_ptr   = start_ptr + len;
    const int *left_ptr  = start_ptr;
    const int *right_ptr = start_ptr + 1;

    int min_diff = abs(*right_ptr - *left_ptr);
    ptrdiff_t best_idx = 0;

    while (right_ptr < end_ptr) {
        int current_diff = abs(*right_ptr - *left_ptr);
        if (current_diff < min_diff) {
            min_diff = current_diff;
            best_idx = left_ptr - start_ptr;
        }
        left_ptr++;
        right_ptr++;
    }

    *min_diff_out = min_diff;
    return best_idx;
}