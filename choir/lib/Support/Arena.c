#include <stdlib.h>

#include <choir/API.h>
#include <choir/Support.h>

#include "Internal.h"


CHAPI_ATTR ChoirArena* CHAPI_CALL
choirArena_Create (const ChoirAllocator* allocator, size_t block_size)
{
    if (allocator == nullptr) {
        allocator = choirLibCAllocator();
    }

    ChoirArena* arena = choirAlloc(allocator, sizeof(*arena));
    choirAssert(arena != nullptr);

    *arena = (ChoirArena) {
        .allocator = allocator,
        .block_size = block_size,
    };
    return arena;
}


CHAPI_ATTR void CHAPI_CALL
choirArena_Destroy (ChoirArena* arena)
{
    if (arena == nullptr) return;

    const ChoirAllocator* allocator = arena->allocator;
    choirAssert(allocator != nullptr);

    for (ChoirArenaBlock* block = arena->blocks; block != nullptr; ) {
        ChoirArenaBlock* next_block = block->next;
        choirDealloc(allocator, block->memory);
        choirDealloc(allocator, block);
        block = next_block;
    }

    *arena = (ChoirArena) {0};
    choirDealloc(allocator, arena);
}


CHAPI_ATTR void* CHAPI_CALL
choirArena_Alloc (ChoirArena* arena, size_t size)
{
    if (arena == nullptr || size == 0) return nullptr;

    size_t alignment = _Alignof(max_align_t);
    choirAssert(alignment > 0);

    size = _choirAlign(size, alignment);
    choirAssert(size > 0);
    choirAssert(0 == size % alignment);

    ChoirArenaBlock* alloc_block = arena->blocks;
    while (alloc_block != nullptr && alloc_block->capacity - _choirAlign(alloc_block->allocated, alignment) < size) {
        alloc_block = alloc_block->next;
    }

    if (alloc_block == nullptr) {
        const ChoirAllocator* allocator = arena->allocator;
        choirAssert(allocator != nullptr);

        alloc_block = choirAlloc(allocator, sizeof(*alloc_block));
        choirAssert(alloc_block != nullptr);

        size_t block_capacity = arena->block_size;
        if (block_capacity < size) block_capacity = size;

        void* block_memory = choirAlloc(allocator, block_capacity);
        choirAssert(block_memory != nullptr);

        *alloc_block = (ChoirArenaBlock) {
            .capacity = block_capacity,
            .memory = block_memory,
            .next = arena->blocks,
        };
        arena->blocks = alloc_block;
    }

    size_t block_memory_offset = _choirAlign(alloc_block->allocated, alignment);

    void* result = alloc_block->memory + block_memory_offset;
    alloc_block->allocated = block_memory_offset + size;

    return result;
}
