#ifndef CHOIR__INTERNAL_H_
#define CHOIR__INTERNAL_H_


#include <choir/API.h>
#include <choir/Enums.h>
#include <choir/Opaque.h>

#include <choir/Support.h>
#include <choir/Core.h>

typedef struct ChoirArenaAllocHeader {
    size_t size;
} ChoirArenaAllocHeader;

typedef struct ChoirArenaPage {
    struct ChoirArenaPage* next;
    void* data;
    size_t size, allocated;
} ChoirArenaPage;

struct ChoirOpaqueArena {
    ChoirAllocatorRef allocator;
    ChoirArenaPage* pages;
    size_t page_size;
};

struct ChoirOpaqueMemoryBuffer {
    ChoirAllocatorRef allocator;
    void* data;
    size_t size;
};


#endif /* CHOIR__INTERNAL_H_ */
