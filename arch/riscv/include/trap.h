#ifndef RISCV_TRAP_H
#define RISCV_TRAP_H

#include <stdint.h>

#define TRAP_SIE_MASK 0b10

void trap_init();
uint64_t trap_status();
void trap_on();
void trap_off();
void trap_push_off();
void trap_pop_off();

#endif //RISCV_TRAP_H
