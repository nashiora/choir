#include <choir/API.h>
#include <choir/Support.h>


CHAPI_ATTR void CHAPI_CALL
_choirDynamicArray_EnsureCapcity (const ChoirAllocator** allocator_ptr, void** data_ptr, size_t* capacity_ptr, size_t element_size, size_t min_capacity)
{
    choirAssert(allocator_ptr != NULL);
    choirAssert(data_ptr != NULL);
    choirAssert(capacity_ptr != NULL);
    choirAssert(element_size > 0);
    choirAssert(min_capacity > 0);

    const ChoirAllocator* allocator = *allocator_ptr;
    if (allocator == NULL) {
        allocator = choirLibCAllocator();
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
