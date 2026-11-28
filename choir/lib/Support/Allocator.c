#include <stdlib.h>

#include <choir/API.h>
#include <choir/Support.h>

#include "Internal.h"


// void* (*alloc_function) (void* userdata, void* memory, size_t old_size, size_t new_size, size_t alignment);


static void*
_choirLibCAllocatorFunction (void* userdata, void* memory, size_t old_size, size_t new_size, size_t alignment)
{
    (void) userdata;
    (void) old_size;
    (void) alignment;

    /*
    if (alignment == 0) {
        alignment = _Alignof(max_align_t);
    } else {
        alignment = _choirValidateAlignment(alignment);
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


CHAPI_ATTR const ChoirAllocator* CHAPI_CALL
choirLibCAllocator (CHAPI_VOID)
{
    static ChoirAllocator libc_allocator = {
        .alloc_function = _choirLibCAllocatorFunction,
    };
    return &libc_allocator;
}


CHAPI_ATTR void* CHAPI_CALL
choirAlloc (const ChoirAllocator* allocator, size_t size)
{
    if (allocator == nullptr) return nullptr;
    return allocator->alloc_function(allocator->userdata, nullptr, 0, size, 0);
}


CHAPI_ATTR void* CHAPI_CALL
choirRealloc (const ChoirAllocator* allocator, void* memory, size_t size)
{
    if (allocator == nullptr) return nullptr;
    return allocator->alloc_function(allocator->userdata, memory, 0, size, 0);
}


CHAPI_ATTR void* CHAPI_CALL
choirDealloc (const ChoirAllocator* allocator, void* memory)
{
    if (allocator == nullptr) return nullptr;
    return allocator->alloc_function(allocator->userdata, memory, 0, 0, 0);
}
