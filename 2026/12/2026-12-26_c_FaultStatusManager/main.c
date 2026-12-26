#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

void set_fault(uint8_t *status, uint8_t bit)
{
    if (status != NULL && bit < 4) {
        *status |= (uint8_t)(UINT8_C(1) << bit);
    }
}

void clear_fault(uint8_t *status, uint8_t bit)
{
    if (status != NULL && bit < 4) {
        *status &= (uint8_t)~(UINT8_C(1) << bit);
    }
}

bool has_fault(uint8_t status, uint8_t bit)
{
    if (bit >= 4) {
        return false;
    }
    return (status & (uint8_t)(UINT8_C(1) << bit)) != 0;
}

uint8_t count_faults(uint8_t status)
{
    uint8_t count = 0;

    status &= UINT8_C(0x0F);
    while (status != 0) {
        status &= (uint8_t)(status - 1);
        ++count;
    }
    return count;
}



/*
## 動作例

初期状態：0x00

set_fault(&status, 0);
set_fault(&status, 2);

状態：0x05
故障数：2

clear_fault(&status, 0);

状態：0x04
故障数：1

has_fault(status, 0); // false
has_fault(status, 2); // true
*/
int main(void)
{
    uint8_t status = UINT8_C(0x00);

    set_fault(&status, 0);
    set_fault(&status, 2);

    printf("状態：0x%02X\n", status);
    printf("故障数：%u\n", (unsigned int)count_faults(status));

    clear_fault(&status, 0);

    printf("状態：0x%02X\n", status);
    printf("故障数：%u\n", (unsigned int)count_faults(status));
    printf("has_fault(status, 0): %s\n", has_fault(status, 0) ? "true" : "false");
    printf("has_fault(status, 2): %s\n", has_fault(status, 2) ? "true" : "false");

    return 0;
}
