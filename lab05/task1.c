/*
 * Лабораторна робота №5, Завдання 1
 * Варіант 15
 * Вихідні параметри та передача за адресою
 */
#include <stdio.h>
#include <ctype.h>

#define MAX_LEN 256

int count_vowels_consonants(const char *str, int *vowels_count, int *consonants_count);

int main(void) {
    char buffer[MAX_LEN];
    int vowels = 0;
    int consonants = 0;

    printf(" Аналіз рядка через вихідні параметри \n");
    printf("Введіть рядок тексту (Англійською): ");
    if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
        fprintf(stderr, "Помилка зчитування рядка.\n");
        return 1;
    }

    int status = count_vowels_consonants(buffer, &vowels, &consonants);
    if (status != 0) {
        fprintf(stderr, "Помилка обробки: передано нульовий покажчик (NULL).\n");
        return 1;
    }

    printf("\nРезультати підрахунку:\n");
    printf("Кількість голосних літер   : %d\n", vowels);
    printf("Кількість приголосних літер: %d\n", consonants);

    return 0;
}

int count_vowels_consonants(const char *str, int *vowels_count, int *consonants_count) {
    if (str == NULL || vowels_count == NULL || consonants_count == NULL) {
        return 1;
    }

    int v = 0;
    int c = 0;

    for (const char *p = str; *p != '\0'; p++) {
        unsigned char ch = (unsigned char)tolower((unsigned char)*p);
        if (ch >= 'a' && ch <= 'z') {
            if (ch == 'a' || ch == 'e' || ch == 'i' || ch == 'o' || ch == 'u' || ch == 'y') {
                v++;
            } else {
                c++;
            }
        }
    }

    *vowels_count = v;
    *consonants_count = c;

    return 0;
}