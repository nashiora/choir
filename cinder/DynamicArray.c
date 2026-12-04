#include "Cinder.h"


void
_cinderDynamicArray_EnsureCapcity (const CinderAllocator** allocator_ptr, void** data_ptr, size_t* capacity_ptr, size_t element_size, size_t min_capacity)
{
    cinderAssert(allocator_ptr != NULL);
    cinderAssert(data_ptr != NULL);
    cinderAssert(capacity_ptr != NULL);
    cinderAssert(element_size > 0);
    cinderAssert(min_capacity > 0);

    const CinderAllocator* allocator = *allocator_ptr;
    if (allocator == NULL) {
        allocator = cinderLibCAllocator();
        *allocator_ptr = allocator;
    }

    size_t capacity = *capacity_ptr;
    if (capacity >= min_capacity) return; /* nothing to do */

    if (capacity == 0) capacity = 64;
    while (capacity < min_capacity) capacity *= 2;
    *capacity_ptr = capacity;

    void* data = *data_ptr;
    data = cinderRealloc(allocator, data, capacity * element_size);
    *data_ptr = data;
}
