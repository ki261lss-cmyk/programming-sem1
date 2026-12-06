/*
 * Лабораторна робота №3, Завдання 3
 * Варіант 15
 * Ручна низькорівнева обробка C-рядків
 */
#include <stdio.h>

#define MAX_LEN 256

int main(void) {
    /* Правило N + 1 байт під нуль-термінатор */
    char str[MAX_LEN + 1];

    printf("Введіть рядок тексту(тільки англійські літери):\n> ");
    if (fgets(str, sizeof(str), stdin) == NULL) {
        fprintf(stderr, "Помилка зчитування рядка.\n");
        return 1;
    }

    int letters = 0;
    int digits = 0;
    int punctuation = 0;

    /* Покрокове сканування  до нуль-термінатора '\0' */
    for (int i = 0; str[i] != '\0'; i++) {
        char c = str[i];

        if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z')) {
            letters++;
        } else if (c >= '0' && c <= '9') {
            digits++;
        } else if (c == '.' || c == ',' || c == '!' || c == '?' ||
                   c == ':' || c == ';' || c == '-' || c == '"' ||
                   c == '\'' || c == '(' || c == ')') {
            punctuation++;
        }
    }

    printf("\nРезультати аналізу рядка:\n");
    printf("Кількість літер            : %d\n", letters);
    printf("Кількість цифр             : %d\n", digits);
    printf("Кількість розділових знаків: %d\n", punctuation);

    return 0;
}