#include <stdarg.h>
#include <stdio.h>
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
    if (dstring == nullptr || string.count == 0) return 0;
    choirDa_PushMany(dstring, string.data, string.count);
    return string.count;
}

CHOIR_API size_t
choirDString_AppendCString (ChoirDString* dstring, const char* string)
{
    if (dstring == nullptr || string == nullptr) return 0;
    size_t string_length = strlen(string);
    choirDa_PushMany(dstring, string, string_length);
    return string_length;
}

CHOIR_API size_t
choirDString_AppendFormat (ChoirDString* dstring, const char* format, ...)
{
    if (dstring == nullptr || format == nullptr) return 0;
    va_list v1, v2;
    va_start(v1, format);

    va_copy(v2, v1);
    int format_length = vsnprintf(nullptr, 0, format, v2);
    va_end(v2);

    if (format_length < 0) {
        va_end(v1);
        return 0;
    }

    size_t count = (size_t) format_length;
    choirDa_EnsureCapacity(dstring, dstring->count + count + 1);
    (void) vsnprintf(dstring->data + dstring->count, count + 1, format, v1);
    dstring->count += count;

    va_end(v1);
    return count;
}
