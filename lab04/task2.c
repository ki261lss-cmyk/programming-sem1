/*
 * Лабораторна робота №4, Завдання 2
 * Варіант 15
 * Емуляція 32-бітного апаратного регістра GPIO
 */
#include <stdio.h>
#include <stdint.h>

uint32_t set_bit(uint32_t reg, uint8_t bit);
uint32_t clear_bit(uint32_t reg, uint8_t bit);
uint32_t toggle_bit(uint32_t reg, uint8_t bit);
uint8_t  check_bit(uint32_t reg, uint8_t bit);
void     print_binary(uint32_t reg);

int main(void) {

    uint32_t gpio_reg = (1U << 28) | (1U << 10) | (1U << 6) | 0x00000005U;

    printf("Емуляція 32-бітного апаратного регістра \n\n");
    printf("Початковий стан (HEX: 0x%08X):\nBIN: ", gpio_reg);
    print_binary(gpio_reg);

    /* 1. Встановити біт 14 */
    printf("\n1. Встановлення біта 14 (set_bit, маска 1U << 14):\n");
    gpio_reg = set_bit(gpio_reg, 14);
    printf("HEX: 0x%08X | BIN: ", gpio_reg);
    print_binary(gpio_reg);

    /* 2. Скинути біт 10 */
    printf("\n2. Скидання біта 10 (clear_bit, маска ~(1U << 10)):\n");
    gpio_reg = clear_bit(gpio_reg, 10);
    printf("HEX: 0x%08X | BIN: ", gpio_reg);
    print_binary(gpio_reg);

    /* 3. Інвертувати біт 6 */
    printf("\n3. Інвертування біта 6 (toggle_bit, маска 1U << 6):\n");
    gpio_reg = toggle_bit(gpio_reg, 6);
    printf("HEX: 0x%08X | BIN: ", gpio_reg);
    print_binary(gpio_reg);

    /* 4. Перевірити стан біта 28 */
    uint8_t bit28_state = check_bit(gpio_reg, 28);
    printf("\n4. Перевірка стану біта 28 (check_bit): %u\n", bit28_state);

    return 0;
}

uint32_t set_bit(uint32_t reg, uint8_t bit) {
    return reg | (1U << bit);
}

uint32_t clear_bit(uint32_t reg, uint8_t bit) {
    return reg & ~(1U << bit);
}

uint32_t toggle_bit(uint32_t reg, uint8_t bit) {
    return reg ^ (1U << bit);
}

uint8_t check_bit(uint32_t reg, uint8_t bit) {
    return (uint8_t)((reg >> bit) & 1U);
}

void print_binary(uint32_t reg) {
    for (int i = 31; i >= 0; i--) {
        printf("%u", (reg >> i) & 1U);
        if (i % 4 == 0 && i != 0) {
            printf(" ");
        }
    }
    printf("\n");
}