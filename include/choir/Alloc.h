#ifndef CHOIR__ALLOC_H_
#define CHOIR__ALLOC_H_


#include "API.h"

CHOIR_API ChoirAllocatorRef  choirLibcAllocator ();
CHOIR_API void*              choirAlloc         (ChoirAllocatorRef allocator, size_t size);
CHOIR_API void*              choirRealloc       (ChoirAllocatorRef allocator, void* memory, size_t size);
CHOIR_API void               choirDealloc       (ChoirAllocatorRef allocator, void* memory);


#endif /* CHOIR__ALLOC_H_ */
