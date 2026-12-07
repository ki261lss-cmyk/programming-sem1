/*
 * Лабораторна робота №4, Завдання 3
 * Варіант 15
 * Пакування та розпакування телеметрії в бітове слово
 */
#include <stdio.h>
#include <stdint.h>

#define ALU_OP_SHIFT  0U
#define ALU_OP_MASK   0x0FU   /* 4 біти: 0b00001111 */

#define REG1_SHIFT    4U
#define REG1_MASK     0x3FU   /* 6 біт:  0b00111111 */

#define REG2_SHIFT    10U
#define REG2_MASK     0x3FU   /* 6 біт:  0b00111111 */

uint16_t pack_instruction(uint8_t alu_op, uint8_t reg1, uint8_t reg2);
void     unpack_instruction(uint16_t word, uint8_t *alu_op, uint8_t *reg1, uint8_t *reg2);
void     print_binary16(uint16_t word);

int main(void) {
    unsigned int in_alu = 0, in_r1 = 0, in_r2 = 0;

    printf(" Пакування формату команди CPU  \n");
    printf("Введіть код операції АЛП (0..15): ");
    if (scanf("%u", &in_alu) != 1 || in_alu > 15) {
        fprintf(stderr, "Помилка: код операції має бути в межах 0..15.\n");
        return 1;
    }

    printf("Введіть номер першого регістра (0..63): ");
    if (scanf("%u", &in_r1) != 1 || in_r1 > 63) {
        fprintf(stderr, "Помилка: номер регістра 1 має бути в межах 0..63.\n");
        return 1;
    }

    printf("Введіть номер другого регістра (0..63): ");
    if (scanf("%u", &in_r2) != 1 || in_r2 > 63) {
        fprintf(stderr, "Помилка: номер регістра 2 має бути в межах 0..63.\n");
        return 1;
    }

    uint16_t packet = pack_instruction((uint8_t)in_alu, (uint8_t)in_r1, (uint8_t)in_r2);

    printf("\nСформоване 16-бітне слово команди:\n");
    printf("HEX: 0x%04X\n", packet);
    printf("BIN: ");
    print_binary16(packet);

    uint8_t out_alu = 0, out_r1 = 0, out_r2 = 0;
    unpack_instruction(packet, &out_alu, &out_r1, &out_r2);

    printf("\nВідновлені після розпакування параметри:\n");
    printf("Код операції АЛП        : %u\n", out_alu);
    printf("Номер першого регістра  : %u\n", out_r1);
    printf("Номер другого регістра  : %u\n", out_r2);

    if (out_alu == in_alu && out_r1 == in_r1 && out_r2 == in_r2) {
        printf("\nВерифікація: УСПІШНО (усі поля ідентичні).\n");
    }

    return 0;
}

uint16_t pack_instruction(uint8_t alu_op, uint8_t reg1, uint8_t reg2) {
    uint16_t word = 0;
    word |= ((uint16_t)(alu_op & ALU_OP_MASK) << ALU_OP_SHIFT);
    word |= ((uint16_t)(reg1   & REG1_MASK)   << REG1_SHIFT);
    word |= ((uint16_t)(reg2   & REG2_MASK)   << REG2_SHIFT);
    return word;
}

void unpack_instruction(uint16_t word, uint8_t *alu_op, uint8_t *reg1, uint8_t *reg2) {
    *alu_op = (uint8_t)((word >> ALU_OP_SHIFT) & ALU_OP_MASK);
    *reg1   = (uint8_t)((word >> REG1_SHIFT)   & REG1_MASK);
    *reg2   = (uint8_t)((word >> REG2_SHIFT)   & REG2_MASK);
}

void print_binary16(uint16_t word) {
    for (int i = 15; i >= 0; i--) {
        printf("%u", (word >> i) & 1U);
        if (i % 4 == 0 && i != 0) {
            printf(" ");
        }
    }
    printf("\n");
}