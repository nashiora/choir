#ifndef CHOIR__SUPPORT_H_
#define CHOIR__SUPPORT_H_


#include <stddef.h>
#include <stdint.h>

#include "API.h"


#define CHOIR_FALSE  (0)
#define CHOIR_TRUE   (!CHOIR_FALSE)

#define CHOIR_STR_FMT  "%.*s"
#define CHOIR_STR_ARG(Str)  (int) (Str).count, (Str).data

#define CHOIR_STR_EMPTY       ((ChoirString) { 0 })
#define CHOIR_STR_CONST(Lit)  ((ChoirString) { .data = "" Lit "", .count = sizeof(Lit) - 1 })

#define CHOIR_STR_SLICE_MAX   ((size_t) -1)


#define choirAssert(Condition)                ((Condition) ? (void) 0 : _choirAssert_TriggerImpl(__FILE__, __LINE__, __func__, #Condition, "Assertion failed"))
#define choirAssertM(Condition, Message)      ((Condition) ? (void) 0 : _choirAssert_TriggerImpl(__FILE__, __LINE__, __func__, #Condition, Message))
#define choirAssertF(Condition, Format, ...)  ((Condition) ? (void) 0 : _choirAssert_TriggerImpl(__FILE__, __LINE__, __func__, #Condition, "" Format "", __VA_ARGS__))

#define choirDa_Push(DynArr, Elem)              (choirAssert((DynArr) != NULL), _choirDynamicArray_EnsureCapcity(&(DynArr)->allocator, (void**) &(DynArr)->data, &(DynArr)->capacity, sizeof(*(DynArr)->data), (DynArr)->count + 1), (DynArr)->data[(DynArr)->count++] = (Elem))
#define choirDa_PushMany(DynArr, Elems, Count)  (choirAssert((DynArr) != NULL), _choirDynamicArray_EnsureCapcity(&(DynArr)->allocator, (void**) &(DynArr)->data, &(DynArr)->capacity, sizeof(*(DynArr)->data), (DynArr)->count + (Count)), memcpy((DynArr)->data + (DynArr)->count, (Elems), (Count) * (sizeof(*(DynArr)->data))), (DynArr)->count += (Count))
#define choirDa_Dealloc(DynArr)                 (choirAssert((DynArr) != NULL), (DynArr)->allocator == NULL || choirDealloc((DynArr)->allocator, (DynArr)->data), (DynArr)->data = NULL, (DynArr)->capacity = 0, (DynArr)->count = 0)


typedef struct ChoirArena   ChoirArena;

typedef int32_t ChoirBool;


typedef struct ChoirAllocator {
    void* userdata;
    void* (*alloc_function) (void* userdata, void* memory, size_t old_size, size_t new_size, size_t alignment);
} ChoirAllocator;

typedef struct ChoirString {
    const char* data;
    size_t count;
} ChoirString;

typedef struct ChoirStrings {
    const ChoirAllocator* allocator;
    ChoirString* data;
    size_t count, capacity;
} ChoirStrings;

typedef struct ChoirDString {
    const ChoirAllocator* allocator;
    char* data;
    size_t count, capacity;
} ChoirDString;


CHAPI_ATTR void                              _choirAssert_TriggerImpl         (const char* file_name, int line_no, const char* function_name, const char* condition, const char* format, ...);
CHAPI_ATTR void CHAPI_CALL                   _choirDynamicArray_EnsureCapcity (const ChoirAllocator** allocator_ptr, void** data_ptr, size_t* capacity_ptr, size_t element_size, size_t min_capacity);


CHAPI_ATTR const ChoirAllocator* CHAPI_CALL  choirLibCAllocator        (CHAPI_VOID);
CHAPI_ATTR void*                 CHAPI_CALL  choirAlloc                (const ChoirAllocator* allocator, size_t size);
CHAPI_ATTR void*                 CHAPI_CALL  choirRealloc              (const ChoirAllocator* allocator, void* memory, size_t size);
CHAPI_ATTR void*                 CHAPI_CALL  choirDealloc              (const ChoirAllocator* allocator, void* memory);

CHAPI_ATTR ChoirString           CHAPI_CALL  choirString               (const char* cstring);
CHAPI_ATTR ChoirString           CHAPI_CALL  choirString_FromData      (const char* data, size_t count);
CHAPI_ATTR ChoirBool             CHAPI_CALL  choirString_Equals        (ChoirString a, ChoirString b);
CHAPI_ATTR ChoirBool             CHAPI_CALL  choirString_EqualsCString (ChoirString a, const char* b);
CHAPI_ATTR ChoirString           CHAPI_CALL  choirString_Slice         (ChoirString string, size_t offset, size_t length);
CHAPI_ATTR size_t                CHAPI_CALL  choirString_SplitInto     (ChoirString string, char c, ChoirString* pieces, size_t pieces_capacity);
CHAPI_ATTR ChoirString           CHAPI_CALL  choirString_TakeUntil     (ChoirString* string, char c);

CHAPI_ATTR void                  CHAPI_CALL  choirDString_Deinit       (ChoirDString* dstring);
CHAPI_ATTR ChoirString           CHAPI_CALL  choirDString_AsString     (ChoirDString* dstring);
CHAPI_ATTR size_t                CHAPI_CALL  choirDString_Append       (ChoirDString* dstring, const char* cstring);
CHAPI_ATTR size_t                CHAPI_CALL  choirDString_AppendNull   (ChoirDString* dstring);
CHAPI_ATTR size_t                CHAPI_CALL  choirDString_AppendChar   (ChoirDString* dstring, char c);
CHAPI_ATTR size_t                CHAPI_CALL  choirDString_AppendString (ChoirDString* dstring, ChoirString string);

CHAPI_ATTR ChoirArena*           CHAPI_CALL  choirArena_Create         (const ChoirAllocator* allocator, size_t block_size);
CHAPI_ATTR void                  CHAPI_CALL  choirArena_Destroy        (ChoirArena* arena);
CHAPI_ATTR void*                 CHAPI_CALL  choirArena_Alloc          (ChoirArena* arena, size_t size);
CHAPI_ATTR ChoirString                       choirArena_SPrintF        (ChoirArena* arena, const char* format, ...);


#endif /* CHOIR__SUPPORT_H_ */
