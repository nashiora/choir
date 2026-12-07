#include <choir/DynamicArray.h>

#include "Internal.h"

CHOIR_API void
_choirDynamicArray_EnsureCapacity (ChoirAllocatorRef* allocator_ptr, void** data_ptr, size_t* capacity_ptr, size_t element_size, size_t min_capacity)
{
    choirAssert(allocator_ptr != nullptr);
    choirAssert(data_ptr != nullptr);
    choirAssert(capacity_ptr != nullptr);
    choirAssert(element_size > 0);

    ChoirAllocatorRef allocator = *allocator_ptr;
    if (allocator == NULL) {
        allocator = choirLibcAllocator();
        *allocator_ptr = allocator;
    }

    size_t capacity = *capacity_ptr;
    if (capacity >= min_capacity) return; /* nothing to do */

    if (capacity == 0) capacity = 64;
    while (capacity < min_capacity) capacity *= 2;
    *capacity_ptr = capacity;

    void* data = *data_ptr;
    data = choirRealloc(allocator, data, capacity * element_size);
    *data_ptr = data;
}
