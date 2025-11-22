#include <trap.h>
#include <csr.h>
#include <types.h>
#include <io.h>

extern void trap_stvec();
extern void trap_mtvec();

void trap_init() {
    w_stvec((uint64_t) trap_stvec); 
}

void trap_kernel() {
    print("Trap cause: ");
    print_int(r_scause());
    asm volatile("wfi");
}

uint64_t trap_status() {
    return (r_sstatus() & TRAP_SIE_MASK) >> 1;
}

void trap_on() {
    w_sstatus(r_sstatus() | TRAP_SIE_MASK);
}

void trap_off() {
    w_sstatus(r_sstatus() & ~TRAP_SIE_MASK);
}

void trap_push_off() {
    struct cpu_t* cpu = cpu_get_info();
    trap_off();
    cpu->int_off_stack++;
}

void trap_pop_off() {
    struct cpu_t* cpu = cpu_get_info();
    if(cpu->int_off_stack == 0)
        return;
    cpu->int_off_stack--;
    if(cpu->int_off_stack == 0)
        trap_on();
}
