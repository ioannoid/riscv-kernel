#include <types.h>
#include <trap.h>

void spinlock_init(struct spinlock_t* sl) {
    sl->locked = 0;
    sl->cpu = 0;
}

void spinlock_acquire(struct spinlock_t* sl) {
    trap_push_off();
    if(spinlock_held(sl))
        return;

    while(__sync_lock_test_and_set(&sl->locked, 1) != 0);

    __sync_synchronize();

    sl->cpu = cpu_get_info();
}

void spinlock_release(struct spinlock_t* sl) {
    if(!spinlock_held(sl))
        return;

    sl->cpu = 0;

    __sync_synchronize();

    __sync_lock_release(&sl->locked);

    trap_pop_off();
}

int spinlock_held(struct spinlock_t* sl) {
    return (sl->locked && sl->cpu == cpu_get_info());
}
