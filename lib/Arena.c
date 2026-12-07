#include <string.h>

#include <choir/Arena.h>

#include "Internal.h"

#define CHOIR_ARENA_ALLOC_HEADER(Ptr)  (((ChoirArenaAllocHeader*) (Ptr)) - 1)

static void*
_choirArena_AllocatorCallback (void* userdata, void* memory, size_t size, size_t alignment)
{
    ChoirArenaRef arena = userdata;
    if (size == 0) return nullptr;
    if (memory == nullptr) {
        return choirArena_Alloc(arena, size);
    } else {
        void* new_memory = choirArena_Alloc(arena, size);
        size_t old_size = CHOIR_ARENA_ALLOC_HEADER(memory)->size;
        memcpy(new_memory, memory, old_size);
        return new_memory;
    }
}

CHOIR_API ChoirArenaRef
choirArena_Create (ChoirAllocatorRef allocator, size_t page_size)
{
    if (allocator == nullptr) allocator = choirLibcAllocator();
    ChoirArenaRef arena = choirAlloc(allocator, sizeof(*arena));
    arena->allocator = allocator;
    arena->page_size = page_size;
    return arena;
}

CHOIR_API void
choirArena_Destroy (ChoirArenaRef arena)
{
    if (arena == nullptr) return;
    ChoirAllocatorRef allocator = arena->allocator;
    for (ChoirArenaPage* page = arena->pages; page != nullptr; ) {
        ChoirArenaPage* next = page->next;
        choirDealloc(allocator, page->data);
        choirDealloc(allocator, page);
        page = next;
    }
    *arena = (struct ChoirOpaqueArena) {};
    choirDealloc(allocator, arena);
}

CHOIR_API ChoirAllocator
choirArena_AsAllocator (ChoirArenaRef arena)
{
    return (ChoirAllocator) {
        .userdata = arena,
        .callback = _choirArena_AllocatorCallback,
    };
}

static ChoirArenaPage*
_choirArena_GetAvailablePage (ChoirArenaRef arena, size_t size, size_t alignment)
{
    ChoirAllocatorRef allocator = arena->allocator;

    for (ChoirArenaPage* page = arena->pages; page != nullptr; page = page->next) {
        size_t page_offset = choirAlign(page->allocated, alignment);
        size_t space_remaining = page->size - page_offset;
        if (space_remaining <= size) return page;
    }

    ChoirArenaPage* new_page = choirAlloc(allocator, sizeof(*new_page));
    if (new_page == nullptr) return nullptr;

    size_t page_size = arena->page_size;
    if (size > page_size) page_size = size;
    void* data = choirAlloc(allocator, page_size);
    if (data == nullptr) {
        choirDealloc(allocator, new_page);
        return nullptr;
    }

    *new_page = (ChoirArenaPage) {
        .data = data,
        .size = page_size,
        .next = arena->pages,
    };

    arena->pages = new_page;
    return new_page;
}

CHOIR_API void*
choirArena_Alloc (ChoirArenaRef arena, size_t size)
{
    if (arena == nullptr) return nullptr;

    size_t alignment = alignof(max_align_t);
    size = choirAlign(size + sizeof(ChoirArenaAllocHeader), alignment);

    ChoirArenaPage* page = _choirArena_GetAvailablePage(arena, size, alignment);
    if (page == nullptr) return nullptr;

    size_t page_offset = choirAlign(page->allocated, alignment);
    void* result = page->data + page_offset;
    page->allocated = page_offset + size;

    ChoirArenaAllocHeader* header = result;
    header->size = size;

    result = header + 1;
    return result;
}
