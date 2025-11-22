#include <stdint.h>

// Defines wrappers for riscv assembly instructions

void w_mstatus(uint64_t val);
uint64_t r_mstatus();

void w_mepc(uint64_t val);
uint64_t r_mepc();

void w_satp(uint64_t val);
uint64_t r_satp();

void w_medeleg(uint64_t val);
void w_mideleg(uint64_t val);

void w_sie(uint64_t val);
uint64_t r_sie();

void w_pmpaddr0(uint64_t val);
void w_pmpcfg0(uint64_t val);

uint64_t r_mhartid();

void w_tp(uint64_t val);
uint64_t r_tp();

uint64_t r_sstatus();

uint64_t int_status();
void int_on();
void int_off();

void w_stvec(uint64_t val);
void w_mtvec(uint64_t val);

void w_sip(uint64_t val);

void s_int();
void m_int();

void w_sepc(uint64_t val);
uint64_t r_sepc();
