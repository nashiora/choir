#include <string.h>
#include <stdlib.h>

#include "Cinder.h"


CinderString
cinderString (const char* cstring)
{
    return (CinderString) {
        .data = cstring,
        .count = strlen(cstring),
    };
}


bool
cinderString_Equals (CinderString a, CinderString b)
{
    if (a.count != b.count) return false;
    return 0 == strncmp(a.data, b.data, a.count);
}


bool
cinderString_EqualsCString (CinderString a, const char* b)
{
    size_t b_count = strlen(b);
    if (a.count != b_count) return false;
    return 0 == strncmp(a.data, b, a.count);
}


CinderString
cinderString_Slice (CinderString string, size_t offset, size_t length)
{
    if (offset >= string.count) return CINDER_STR_EMPTY;

    size_t max_length = string.count - offset;
    if (length > max_length) length = max_length;

    if (length == 0) return CINDER_STR_EMPTY;

    return (CinderString) {
        .data = string.data + offset,
        .count = length,
    };
}


size_t
cinderString_SplitInto (CinderString string, char c, CinderString* pieces, size_t pieces_capacity)
{
    if (string.count == 0 || pieces == nullptr || pieces_capacity == 0) return 0;

    size_t count = 0;
    while (
        count < pieces_capacity &&
        string.count > 0 &&
        ((pieces[count] = cinderString_TakeUntil(&string, c)), pieces[count].count > 0)
    ) {
        count++;
    }

    return count;
}


CinderString
cinderString_TakeUntil (CinderString* string, char c)
{
    const char* where = memchr(string->data, c, string->count);
    bool found = where != nullptr;
    if (!found) where = string->data + string->count;

    size_t count = where - string->data;
    CinderString result = {
        .data = string->data,
        .count = count,
    };

    string->data += result.count + (size_t) found;
    string->count -= result.count + (size_t) found;

    return result;
}
