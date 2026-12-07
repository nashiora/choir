#include <stdlib.h>

#include <choir/Alloc.h>

#include "Internal.h"

static void*
_choirLibcAllocator_Callback (void* userdata, void* memory, size_t size, size_t alignment)
{
    (void) userdata;
    (void) alignment;

    if (memory == nullptr) {
        return calloc(1, size);
    } else if (size != 0) {
        return realloc(memory, size);
    } else {
        free(memory);
        return nullptr;
    }
}

CHOIR_API ChoirAllocatorRef
choirLibcAllocator ()
{
    static ChoirAllocator allocator = {
        .userdata = nullptr,
        .callback = _choirLibcAllocator_Callback,
    };
    return &allocator;
}

CHOIR_API void*
choirAlloc (ChoirAllocatorRef allocator, size_t size)
{
    if (allocator == nullptr) return nullptr;
    return allocator->callback(allocator->userdata, nullptr, size, alignof(max_align_t));
}

CHOIR_API void*
choirRealloc (ChoirAllocatorRef allocator, void* memory, size_t size)
{
    if (allocator == nullptr) return nullptr;
    return allocator->callback(allocator->userdata, memory, size, alignof(max_align_t));
}

CHOIR_API void
choirDealloc (ChoirAllocatorRef allocator, void* memory)
{
    if (allocator == nullptr) return;
    (void) allocator->callback(allocator->userdata, memory, 0, 0);
}
