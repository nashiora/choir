#ifndef CHOIR__API_H
#define CHOIR__API_H


#include <stdint.h>
#include <stddef.h>


#define CHOIR_API

#define CHOIR_FALSE  (0)
#define CHOIR_TRUE   (!CHOIR_FALSE)

typedef int32_t ChoirBool;

typedef struct ChoirAllocator {
    void* userdata;
    void* (*callback) (void* userdata, void* memory, size_t size, size_t alignment);
} ChoirAllocator;

typedef const ChoirAllocator* ChoirAllocatorRef;


#endif /* CHOIR__API_H */
