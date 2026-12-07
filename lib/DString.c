#include <string.h>

#include <choir/String.h>

#include "Internal.h"

CHOIR_API void
choirDString_Deinit (ChoirDString* dstring)
{
    if (dstring == nullptr) return;
    choirDa_Dealloc(dstring);
}

CHOIR_API ChoirString
choirDString_AsString (ChoirDString* dstring)
{
    if (dstring == nullptr) return (ChoirString) {0};
    return (ChoirString) {
        .data = dstring->data,
        .count = dstring->count,
    };
}

CHOIR_API size_t
choirDString_Append (ChoirDString* dstring, const char* cstring)
{
    if (dstring == nullptr) return 0;
    size_t cstring_length = strlen(cstring);
    choirDa_PushMany(dstring, cstring, cstring_length);
    return cstring_length;
}

CHOIR_API size_t
choirDString_AppendCharNull (ChoirDString* dstring)
{
    if (dstring == nullptr) return 0;
    choirDa_Push(dstring, 0);
    return 1;
}

CHOIR_API size_t
choirDString_AppendChar (ChoirDString* dstring, char c)
{
    if (dstring == nullptr) return 0;
    choirDa_Push(dstring, c);
    return 1;
}

CHOIR_API size_t
choirDString_AppendString (ChoirDString* dstring, ChoirString string)
{
    if (dstring == nullptr) return 0;
    choirDa_PushMany(dstring, string.data, string.count);
    return string.count;
}
