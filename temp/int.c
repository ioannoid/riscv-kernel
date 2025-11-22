#include <int.h>
#include <asm.h>
#include <types.h>
#include <io.h>

void init_int() {
    w_stvec((uint64_t) s_int); 
}

void int_kernel() {
    print("Test\n");
    w_sepc(r_sepc() + 4); 
}

void push_off_int() {
    struct cpu_t* cpu = get_cpu();
    int_off();
    cpu->int_off_stack++;
}

void pop_off_int() {
    struct cpu_t* cpu = get_cpu();
    if(cpu->int_off_stack == 0)
        return;
    cpu->int_off_stack--;
    if(cpu->int_off_stack == 0)
        int_on();
}
