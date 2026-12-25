/*
 * Лабораторна робота №5, Завдання 2
 * Варіант 15
 * Модифікація 32-бітного апаратного регістра «на місці» через покажчик:
 * Встановити в 1 біт 14; скинути в 0 біт 10; інвертувати біт 1; перевірити стан біта 26.
 */
#include <stdio.h>
#include <stdint.h>

#define BIT_CONFIG 14U
#define BIT_LOCK   10U
#define BIT_MODE   1U
#define BIT_STATUS 26U

void configure_register(uint32_t *reg);
int  check_status_flag(const uint32_t *reg, uint8_t bit_pos);
void print_binary32(uint32_t reg);

int main(void) {
    uint32_t hw_reg = (1U << 26) | (1U << 10) | (1U << 1) | 0x00000010U;

    printf(" Керування 32-бітним регістром через покажчик \n\n");
    printf("Стан регістра ДО конфігурації:\n");
    printf("HEX: 0x%08X | BIN: ", hw_reg);
    print_binary32(hw_reg);

    configure_register(&hw_reg);

    printf("\nСтан регістра ПІСЛЯ конфігурації (set 14, clear 10, toggle 1):\n");
    printf("HEX: 0x%08X | BIN: ", hw_reg);
    print_binary32(hw_reg);

    int flag26 = check_status_flag(&hw_reg, BIT_STATUS);
    printf("\nСтан статусного біта %u (check_status_flag): %d\n", BIT_STATUS, flag26);

    return 0;
}

void configure_register(uint32_t *reg) {
    if (reg == NULL) {
        return;
    }

    /* 1. Встановити біт 14 в 1 через побітове АБО */
    *reg |= (1U << BIT_CONFIG);

    /* 2. Скинути біт 10 в 0 через побітове І з інверсією маски */
    *reg &= ~(1U << BIT_LOCK);

    /* 3. Інвертувати біт 1 через побітове XOR */
    *reg ^= (1U << BIT_MODE);
}

int check_status_flag(const uint32_t *reg, uint8_t bit_pos) {
    if (reg == NULL || bit_pos >= 32U) {
        return 0;
    }
    return (int)((*reg >> bit_pos) & 1U);
}

void print_binary32(uint32_t reg) {
    for (int i = 31; i >= 0; i--) {
        printf("%u", (reg >> i) & 1U);
        if (i % 4 == 0 && i != 0) {
            printf(" ");
        }
    }
    printf("\n");
}