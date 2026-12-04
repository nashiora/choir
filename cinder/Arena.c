#include <stdlib.h>

#include "Cinder.h"


CinderArena*
cinderArena_Create (const CinderAllocator* allocator, size_t block_size)
{
    if (allocator == nullptr) {
        allocator = cinderLibCAllocator();
    }

    CinderArena* arena = cinderAlloc(allocator, sizeof(*arena));
    cinderAssert(arena != nullptr);

    *arena = (CinderArena) {
        .allocator = allocator,
        .block_size = block_size,
    };
    return arena;
}


void
cinderArena_Destroy (CinderArena* arena)
{
    if (arena == nullptr) return;

    const CinderAllocator* allocator = arena->allocator;
    cinderAssert(allocator != nullptr);

    for (CinderArenaBlock* block = arena->blocks; block != nullptr; ) {
        CinderArenaBlock* next_block = block->next;
        cinderDealloc(allocator, block->memory);
        cinderDealloc(allocator, block);
        block = next_block;
    }

    *arena = (CinderArena) {0};
    cinderDealloc(allocator, arena);
}


void*
cinderArena_Alloc (CinderArena* arena, size_t size)
{
    if (arena == nullptr || size == 0) return nullptr;

    size_t alignment = _Alignof(max_align_t);
    cinderAssert(alignment > 0);

    size = _cinderAlign(size, alignment);
    cinderAssert(size > 0);
    cinderAssert(0 == size % alignment);

    CinderArenaBlock* alloc_block = arena->blocks;
    while (alloc_block != nullptr && alloc_block->capacity - _cinderAlign(alloc_block->allocated, alignment) < size) {
        alloc_block = alloc_block->next;
    }

    if (alloc_block == nullptr) {
        const CinderAllocator* allocator = arena->allocator;
        cinderAssert(allocator != nullptr);

        alloc_block = cinderAlloc(allocator, sizeof(*alloc_block));
        cinderAssert(alloc_block != nullptr);

        size_t block_capacity = arena->block_size;
        if (block_capacity < size) block_capacity = size;

        void* block_memory = cinderAlloc(allocator, block_capacity);
        cinderAssert(block_memory != nullptr);

        *alloc_block = (CinderArenaBlock) {
            .capacity = block_capacity,
            .memory = block_memory,
            .next = arena->blocks,
        };
        arena->blocks = alloc_block;
    }

    size_t block_memory_offset = _cinderAlign(alloc_block->allocated, alignment);

    void* result = alloc_block->memory + block_memory_offset;
    alloc_block->allocated = block_memory_offset + size;

    return result;
}
