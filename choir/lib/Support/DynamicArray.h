#ifndef CHOIR__SUPPORT__DYNAMIC_ARRAY_H_
#define CHOIR__SUPPORT__DYNAMIC_ARRAY_H_


// TODO(local): remove libc assert.h
#include <assert.h>

#include <choir/API.h>
#include <choir/Support.h>


static inline void CHAPI_CALL
_choirDynamicArray_EnsureCapcity (const ChoirAllocator** allocator_ptr, void** data_ptr, size_t* capacity_ptr, size_t element_size, size_t min_capacity)
{
    assert(allocator_ptr != NULL);
    assert(data_ptr != NULL);
    assert(capacity_ptr != NULL);
    assert(element_size > 0);
    assert(min_capacity > 0);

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


#define choirDa_Push(DynArr, Elem)  (assert((DynArr) != NULL), _choirDynamicArray_EnsureCapcity(&(DynArr)->allocator, (void**) &(DynArr)->data, &(DynArr)->capacity, sizeof(*(DynArr)->data), (DynArr)->count + 1), (DynArr)->data[(DynArr)->count++] = (Elem))
#define choirDa_PushMany(DynArr, Elems, Count)  (assert((DynArr) != NULL), _choirDynamicArray_EnsureCapcity(&(DynArr)->allocator, (void**) &(DynArr)->data, &(DynArr)->capacity, sizeof(*(DynArr)->data), (DynArr)->count + (Count)), memcpy((DynArr)->data + (DynArr)->count, (Elems), (Count) * (sizeof(*(DynArr)->data))), (DynArr)->count += (Count))
#define choirDa_Dealloc(DynArr)     (assert((DynArr) != NULL), (DynArr)->allocator == NULL || choirDealloc((DynArr)->allocator, (DynArr)->data), (DynArr)->data = NULL, (DynArr)->capacity = 0, (DynArr)->count = 0)


#endif /* CHOIR__SUPPORT__DYNAMIC_ARRAY_H_ */
