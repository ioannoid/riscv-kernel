#include <memory.h>
#include <types.h>
#include <io.h>

// struct alloc_entry {
//     struct alloc_entry* next;
//     size_t bytes;
//     uint64_t address;
//     uint8_t allocated;
// };

struct alloc_list {
    struct alloc_entry* head;
    uint8_t initialized;
} entry_list;

struct spinlock_t memory_lock;

extern char memory_start[];
uint64_t alloc_begin;

void memory_init() {
    spinlock_init(&memory_lock);
    entry_list.head = 0;
    entry_list.initialized = 0;
    alloc_begin = (uint64_t) &memory_start;
}

void* alloc(size_t bytes) {
    spinlock_acquire(&memory_lock);

    struct alloc_entry** cur_entry = &entry_list.head;
    struct alloc_entry** prev_entry = 0;

    int unallocated = 0;

    while(*cur_entry != 0) {
        if(bytes <= (*cur_entry)->bytes && !(*cur_entry)->allocated) {
            unallocated = 1;
            break;
        }
        prev_entry = cur_entry;
        cur_entry = &(*cur_entry)->next;
    }

    uint64_t address;

    if(!entry_list.initialized) {
        *cur_entry = (struct alloc_entry*)(alloc_begin + bytes); 

        (*cur_entry)->next = 0;
        (*cur_entry)->bytes = bytes;

        (*cur_entry)->address = alloc_begin;

        (*cur_entry)->allocated = 1;

        entry_list.initialized = 1;

        address = alloc_begin;
    } 
    else if(unallocated) {
        (*cur_entry)->allocated = 1;
        address = (*cur_entry)->address;
    }
    else {
        address = (uint64_t)(*prev_entry + 1);
        (*prev_entry)->next = (struct alloc_entry*)(address + bytes);
        (*prev_entry)->next->bytes = bytes;
        (*prev_entry)->next->address = (uint64_t) address;
        (*prev_entry)->next->allocated = 1;
    }
    
    spinlock_release(&memory_lock);
    return (void*) address;
} 

void free(void* ptr) {
    struct alloc_entry* cur_entry = entry_list.head;

    while(cur_entry != 0) {
        if(cur_entry->address == (uint64_t) ptr && cur_entry->allocated) {
            spinlock_acquire(&memory_lock);

            cur_entry->allocated = 0;

            spinlock_release(&memory_lock);
            return;
        }
        cur_entry = cur_entry->next;
    }
}

void memcpy(void* dst, const void* src, size_t bytes) {
    if(dst == 0) print("memcpy error\n");

    char* char_dst = (char*) dst;
    const char* char_src = (const char*) src;
    
    for(size_t i = 0; i < bytes; i++) char_dst[i] = char_src[i];
}

void strcpy(char* dst, const char* src) {
    if(dst == 0) print("strcpy error\n");

    size_t i = 0;

    do {
        dst[i] = src[i];
    } while(dst[i++] != '\0');
}
