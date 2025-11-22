#ifndef IO_H
#define IO_H

#include <stdint.h>

void io_init();
void putchar(char c);
void print(const char* str);
void print_int(uint64_t uint);

#endif //IO_H
