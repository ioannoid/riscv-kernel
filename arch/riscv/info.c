#include <types.h>
#include <csr.h>
#include <mem.h>

struct cpu_t cpu_table[NUMCPU];

void cpu_table_init() {
    struct cpu_t* cpu = &cpu_table[r_tp()];
    cpu->int_off_stack = 0;
}

struct cpu_t* cpu_get_info() {
    return &cpu_table[r_tp()];
}

uint64_t cpu_get_id() {
    return r_tp();
}
