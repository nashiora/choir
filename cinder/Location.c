#include <string.h>

#include "Cinder.h"


CinderString
cinderLocation_GetSpelling(CinderLocation location)
{
    const CinderSource* source = location.source;
    return cinderString_Slice(source->text, location.offset, location.length);
}


CinderLocationInfo
cinderLocation_SeekInfo (CinderLocation location)
{
    const CinderSource* source = location.source;

    CinderLocationInfo result = {
        .source = source,
        .line = 1,
        .column = 1,
        .offset = location.offset,
        .length = location.length,
    };
    if (source == nullptr) return result;

    CinderString text = source->text;

    const char* begin = text.data;
    const char* end = text.data + text.count;

    const char* line_begin = begin;

    for (const char* cur = begin, *stop = begin + location.offset; cur < stop && cur < end; cur++) {
        if (*cur == '\n') {
            line_begin = cur + 1;
            result.line++;
            result.column = 1;
        }
    }

    const char* line_end = memchr(line_begin, '\n', end - line_begin);
    if (line_end == nullptr) line_end = end;

    result.line_text = (CinderString) {
        .data = line_begin,
        .count = line_end - line_begin - 1,
    };

    return result;
}
