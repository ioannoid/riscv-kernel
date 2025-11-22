#include <io.h>
#include <types.h>

struct spinlock_t io_lock;
unsigned char* uart = (unsigned char*) 0x10000000;

void io_init() {
    spinlock_init(&io_lock);
}

void putchar(char c) {
    spinlock_acquire(&io_lock);
    *uart = c;
    spinlock_release(&io_lock);
}

void print(const char* str) {
    spinlock_acquire(&io_lock);
    while(*str != '\0') {
        *uart = *str;
        str++;
    }
    spinlock_release(&io_lock);
}

void print_int(uint64_t uint) {
    spinlock_acquire(&io_lock);
    
    char int_str[20];
    
    int i = 19;

    while(i != 0) {
        int_str[i] = uint % 10;
        uint /= 10;
        if(uint == 0) break;
        i--;
    }
    
    for(; i < 20; i++) *uart = int_str[i] + '0';
    *uart = '\n';

    spinlock_release(&io_lock);
}
