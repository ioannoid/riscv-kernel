#ifndef TYPES_H
#define TYPES_H

#include <stdint.h>

// Common header for kernel level types

struct cpu_t { // Holds per CPU information
    uint16_t int_off_stack;
};

void cpu_table_init();
struct cpu_t* cpu_get_info();
uint64_t cpu_get_id();

struct spinlock_t { // Spinlock type
    uint8_t locked;
    struct cpu_t* cpu;
};

void spinlock_init(struct spinlock_t* sl);
void spinlock_acquire(struct spinlock_t* sl);
void spinlock_release(struct spinlock_t* sl);
int spinlock_held(struct spinlock_t* sl);

#endif //TYPES_H
