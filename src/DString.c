#include <string.h>

#include "Cinder.h"


void
cinderDString_Deinit (CinderDString* dstring)
{
    if (dstring == nullptr) return;
    cinderDa_Dealloc(dstring);
}


CinderString
cinderDString_AsString (CinderDString* dstring)
{
    if (dstring == nullptr) return (CinderString) {0};
    return (CinderString) {
        .data = dstring->data,
        .count = dstring->count,
    };
}


size_t
cinderDString_Append (CinderDString* dstring, const char* cstring)
{
    if (dstring == nullptr) return 0;
    size_t cstring_length = strlen(cstring);
    cinderDa_PushMany(dstring, cstring, cstring_length);
    return cstring_length;
}


size_t
cinderDString_AppendCharNull (CinderDString* dstring)
{
    if (dstring == nullptr) return 0;
    cinderDa_Push(dstring, 0);
    return 1;
}


size_t
cinderDString_AppendChar (CinderDString* dstring, char c)
{
    if (dstring == nullptr) return 0;
    cinderDa_Push(dstring, c);
    return 1;
}


size_t
cinderDString_AppendString (CinderDString* dstring, CinderString string)
{
    if (dstring == nullptr) return 0;
    cinderDa_PushMany(dstring, string.data, string.count);
    return string.count;
}
