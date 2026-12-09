#ifndef CHOIR__STRING_H_
#define CHOIR__STRING_H_


#include "API.h"
#include "Opaque.h"

#define CHOIR_STR_FMT         "%.*s"
#define CHOIR_STR_ARG(Str)    (int) (Str).count, (Str).data

#define CHOIR_STR_EMPTY       ((ChoirString) { 0 })
#define CHOIR_STR_CONST(Lit)  ((ChoirString) { .data = "" Lit "", .count = sizeof(Lit) - 1 })

#define CHOIR_STR_SLICE_MAX   ((size_t) -1)

typedef struct ChoirString {
    const char* data;
    size_t count;
} ChoirString;

typedef struct ChoirStrings {
    ChoirAllocatorRef allocator;
    ChoirString* data;
    size_t capacity, count;
} ChoirStrings;

typedef struct ChoirDString {
    ChoirAllocatorRef allocator;
    char* data;
    size_t capacity, count;
} ChoirDString;

CHOIR_API ChoirString  choirString                          (const char* cstring);
CHOIR_API ChoirString  choirString_FromData                 (const char* data, size_t count);
CHOIR_API bool         choirString_Equals                   (ChoirString a, ChoirString b);
CHOIR_API bool         choirString_EqualsCString            (ChoirString a, const char* b);
CHOIR_API ChoirString  choirString_Slice                    (ChoirString string, size_t offset, size_t length);
CHOIR_API ChoirString  choirString_TrimRight                (ChoirString string);
CHOIR_API size_t       choirString_SplitInto                (ChoirString string, char c, ChoirString* pieces, size_t pieces_capacity);
CHOIR_API ChoirString  choirString_TakeUntil                (ChoirString* string, char c);

CHOIR_API void         choirDString_Deinit                  (ChoirDString* dstring);
CHOIR_API ChoirString  choirDString_AsString                (ChoirDString* dstring);
CHOIR_API size_t       choirDString_Append                  (ChoirDString* dstring, const char* cstring);
CHOIR_API size_t       choirDString_AppendNull              (ChoirDString* dstring);
CHOIR_API size_t       choirDString_AppendChar              (ChoirDString* dstring, char c);
CHOIR_API size_t       choirDString_AppendString            (ChoirDString* dstring, ChoirString string);
CHOIR_API size_t       choirDString_AppendCString           (ChoirDString* dstring, const char* cstring);
CHOIR_API size_t       choirDString_AppendFormat            (ChoirDString* dstring, const char* format, ...);


#endif /* CHOIR__STRING_H_ */
