#include <stdlib.h>

#include "Cinder.h"


// void* (*alloc_function) (void* userdata, void* memory, size_t old_size, size_t new_size, size_t alignment);


static void*
_cinderLibCAllocatorFunction (void* userdata, void* memory, size_t old_size, size_t new_size, size_t alignment)
{
    (void) userdata;
    (void) old_size;
    (void) alignment;

    /*
    if (alignment == 0) {
        alignment = _Alignof(max_align_t);
    } else {
        alignment = _cinderValidateAlignment(alignment);
    }
    */

    if (memory == nullptr) {
        if (new_size == 0) return nullptr;
        return malloc(new_size);
    }

    if (new_size == 0) {
        free(memory);
        return nullptr;
    }

    return realloc(memory, new_size);
}


const CinderAllocator*
cinderLibCAllocator ()
{
    static CinderAllocator libc_allocator = {
        .alloc_function = _cinderLibCAllocatorFunction,
    };
    return &libc_allocator;
}


void*
cinderAlloc (const CinderAllocator* allocator, size_t size)
{
    if (allocator == nullptr) return nullptr;
    return allocator->alloc_function(allocator->userdata, nullptr, 0, size, 0);
}


void*
cinderRealloc (const CinderAllocator* allocator, void* memory, size_t size)
{
    if (allocator == nullptr) return nullptr;
    return allocator->alloc_function(allocator->userdata, memory, 0, size, 0);
}


void*
cinderDealloc (const CinderAllocator* allocator, void* memory)
{
    if (allocator == nullptr) return nullptr;
    return allocator->alloc_function(allocator->userdata, memory, 0, 0, 0);
}
