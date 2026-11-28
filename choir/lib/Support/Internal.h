#ifndef CHOIR__SUPPORT__INTERNAL_H_
#define CHOIR__SUPPORT__INTERNAL_H_


#include <choir/API.h>
#include <choir/Support.h>


struct ChoirDString {
    const ChoirAllocator* allocator;
    char* data;
    size_t count;
    size_t capacity;
};

typedef struct ChoirArenaBlock {
    struct ChoirArenaBlock* next;
    void* memory;
    size_t allocated;
    size_t capacity;
} ChoirArenaBlock;

struct ChoirArena {
    const ChoirAllocator* allocator;
    ChoirArenaBlock* blocks;
    size_t block_size;
};


static inline size_t
_choirValidateAlignment(size_t alignment)
{
    size_t result = alignment - 1;
    result |= result >> 1;
    result |= result >> 2;
    result |= result >> 4;
    result |= result >> 8;
    result |= result >> 16;
    result |= result >> 32;
    return result + 1;
}


static inline size_t
_choirAlign(size_t size, size_t alignment)
{
    return size + ((alignment - (size % alignment)) % alignment);
}


#endif /* CHOIR__SUPPORT__INTERNAL_H_ */
