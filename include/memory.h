#ifndef MEMORY_H
#define MEMORY_H

#include <stddef.h>
#include <stdint.h>

void memory_init();
void* alloc(size_t bytes);
void free(void* ptr);
void memcpy(void* dst, const void* src, size_t bytes);
void strcpy(char* dst, const char* src);

struct alloc_entry {
    struct alloc_entry* next;
    size_t bytes;
    uint64_t address;
    uint8_t allocated;
};

#endif //MEMORY_H
