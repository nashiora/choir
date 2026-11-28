#include <string.h>

#include <choir/Support.h>

#include "DynamicArray.h"


CHAPI_ATTR void CHAPI_CALL
choirDString_Deinit (ChoirDString* dstring)
{
    if (dstring == nullptr) return;
    choirDa_Dealloc(dstring);
}


CHAPI_ATTR ChoirString CHAPI_CALL
choirDString_AsString (ChoirDString* dstring)
{
    if (dstring == nullptr) return (ChoirString) {0};
    return (ChoirString) {
        .data = dstring->data,
        .count = dstring->count,
    };
}


CHAPI_ATTR size_t CHAPI_CALL
choirDString_Append (ChoirDString* dstring, const char* cstring)
{
    if (dstring == nullptr) return 0;
    size_t cstring_length = strlen(cstring);
    choirDa_PushMany(dstring, cstring, cstring_length);
    return cstring_length;
}


CHAPI_ATTR size_t CHAPI_CALL
choirDString_AppendCharNull (ChoirDString* dstring)
{
    if (dstring == nullptr) return 0;
    choirDa_Push(dstring, 0);
    return 1;
}


CHAPI_ATTR size_t CHAPI_CALL
choirDString_AppendChar (ChoirDString* dstring, char c)
{
    if (dstring == nullptr) return 0;
    choirDa_Push(dstring, c);
    return 1;
}


CHAPI_ATTR size_t CHAPI_CALL
choirDString_AppendString (ChoirDString* dstring, ChoirString string)
{
    if (dstring == nullptr) return 0;
    choirDa_PushMany(dstring, string.data, string.count);
    return string.count;
}
