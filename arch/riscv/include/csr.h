#ifndef RISCV_CSR_H
#define RISCV_CSR_H

#include <stdint.h>

// Defines wrappers for reading and writing to CSRs for riscv

inline void w_mstatus(uint64_t val) {
    asm volatile("csrw mstatus, %0" : : "r" (val));
}

inline uint64_t r_mstatus() {
    uint64_t x;
    asm volatile("csrr %0, mstatus" : "=r" (x));
    return x;
}

inline void w_mepc(uint64_t val) {
    asm volatile("csrw mepc, %0" : : "r" (val));
}

inline uint64_t r_mepc() {
    uint64_t x;
    asm volatile("csrr %0, mepc" : "=r" (x));
    return x;
}

inline void w_satp(uint64_t val) {
    asm volatile("csrw satp, %0" : : "r" (val));
}

inline uint64_t r_satp() {
    uint64_t x;
    asm volatile("csrr %0, satp" : "=r" (x));
    return x;
}

inline void w_medeleg(uint64_t val) {
    asm volatile("csrw medeleg, %0" : : "r" (val));
}

inline void w_mideleg(uint64_t val) {
    asm volatile("csrw mideleg, %0" : : "r" (val));
}

inline void w_sie(uint64_t val) {
    asm volatile("csrw sie, %0" : : "r" (val));
}

inline uint64_t r_sie() {
    uint64_t x;
    asm volatile("csrr %0, sie" : "=r" (x));
    return x;
}

inline void w_pmpaddr0(uint64_t val) {
    asm volatile("csrw pmpaddr0, %0" : : "r" (val));
}

inline void w_pmpcfg0(uint64_t val) {
    asm volatile("csrw pmpcfg0, %0" : : "r" (val));
}

inline uint64_t r_mhartid() {
    uint64_t x;
    asm volatile("csrr %0, mhartid" : "=r" (x));
    return x;
}

inline void w_tp(uint64_t val) {
    asm volatile("mv tp, %0" : : "r" (val));
}

inline uint64_t r_tp() {
    uint64_t x;
    asm volatile("mv %0, tp" : "=r" (x));
    return x;
}

inline void w_sstatus(uint64_t val) {
    asm volatile("csrw sstatus, %0" : : "r" (val));
}

inline uint64_t r_sstatus() {
    uint64_t x;
    asm volatile("csrr %0, sstatus" : "=r" (x));
    return x;
}

inline void w_stvec(uint64_t val) {
    asm volatile("csrw stvec, %0" : : "r" (val));
}

inline void w_mtvec(uint64_t val) {
    asm volatile("csrw mtvec, %0" : : "r" (val));
}

inline void w_sip(uint64_t val) {
    asm volatile("csrw sip, %0" : : "r" (val));
}

inline void w_sepc(uint64_t val) {
    asm volatile("csrw sepc, %0" : : "r" (val));
}

inline uint64_t r_sepc() {
    uint64_t x;
    asm volatile("csrr %0, sepc" : "=r" (x));
    return x;
}

inline uint64_t r_scause() {
    uint64_t x;
    asm volatile("csrr %0, scause" : "=r" (x));
    return x;
}

#endif //RISCV_CSR_H
