#ifndef CHOIR__DYNAMIC_ARRAY_H_
#define CHOIR__DYNAMIC_ARRAY_H_


#include "API.h"

#include "Alloc.h"
#include "Assert.h"

#define CHOIR_DA_FIELDS(Type) ChoirAllocatorRef allocator; Type* data; size_t capacity, count
#define CHOIR_DA_TYPE(Type) struct { CHOIR_DA_FIELDS(Type); }

#define choirDa_EnsureCapacity(Arr, MinCap)  (choirAssert(Arr), _choirDynamicArray_EnsureCapacity(&(Arr)->allocator, (void**) &(Arr)->data, &(Arr)->capacity, sizeof(*(Arr)->data), (MinCap)))
#define choirDa_Push(Arr, Elem)              (choirDa_EnsureCapacity(Arr, (Arr)->count + 1), (Arr)->data[(Arr)->count++] = (Elem))
#define choirDa_PushMany(Arr, Elems, Count)  (choirDa_EnsureCapacity(Arr, (Arr)->count + (Count)), memcpy((Arr)->data + (Arr)->count, (Elems), (Count) * (sizeof(*(Arr)->data))), (Arr)->count += (Count))
#define choirDa_Dealloc(Arr)                 (choirAssert(Arr), choirDealloc((Arr)->allocator, (Arr)->data), (Arr)->data = NULL, (Arr)->count = (Arr)->capacity = 0)

CHOIR_API void  _choirDynamicArray_EnsureCapacity (ChoirAllocatorRef* allocator_ptr, void** data_ptr, size_t* capacity_ptr, size_t element_size, size_t min_capacity);


#endif /* CHOIR__DYNAMIC_ARRAY_H_ */
