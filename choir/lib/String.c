#include <string.h>
#include <stdlib.h>

#include <choir/Support.h>


CHAPI_ATTR ChoirString CHAPI_CALL
choirString (const char* cstring)
{
    return (ChoirString) {
        .data = cstring,
        .count = strlen(cstring),
    };
}


CHAPI_ATTR ChoirBool CHAPI_CALL
choirString_Equals (ChoirString a, ChoirString b)
{
    if (a.count != b.count) return CHOIR_FALSE;
    return 0 == strncmp(a.data, b.data, a.count);
}


CHAPI_ATTR ChoirBool CHAPI_CALL
choirString_EqualsCString (ChoirString a, const char* b)
{
    size_t b_count = strlen(b);
    if (a.count != b_count) return CHOIR_FALSE;
    return 0 == strncmp(a.data, b, a.count);
}


CHAPI_ATTR ChoirString CHAPI_CALL
choirString_Slice (ChoirString string, size_t offset, size_t length)
{
    if (offset >= string.count) return CHOIR_STR_EMPTY;

    size_t max_length = string.count - offset;
    if (length > max_length) length = max_length;

    if (length == 0) return CHOIR_STR_EMPTY;

    return (ChoirString) {
        .data = string.data + offset,
        .count = length,
    };
}


CHAPI_ATTR size_t CHAPI_CALL
choirString_SplitInto (ChoirString string, char c, ChoirString* pieces, size_t pieces_capacity)
{
    if (string.count == 0 || pieces == nullptr || pieces_capacity == 0) return 0;

    size_t count = 0;
    while (
        count < pieces_capacity &&
        string.count > 0 &&
        ((pieces[count] = choirString_TakeUntil(&string, c)), pieces[count].count > 0)
    ) {
        count++;
    }

    return count;
}


CHAPI_ATTR ChoirString CHAPI_CALL
choirString_TakeUntil (ChoirString* string, char c)
{
    const char* where = memchr(string->data, c, string->count);
    ChoirBool found = where != nullptr;
    if (!found) where = string->data + string->count;

    size_t count = where - string->data;
    ChoirString result = {
        .data = string->data,
        .count = count,
    };

    string->data += result.count + (size_t) found;
    string->count -= result.count + (size_t) found;

    return result;
}
