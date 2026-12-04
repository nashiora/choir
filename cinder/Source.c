#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "Cinder.h"


#if defined(_WIN32)
#  define ftell  _ftelli64
#endif


bool
_cinderReadFileText(CinderString* out_text, const char* file_path)
{
    if (out_text == nullptr) return false;

    bool result = false;

    CinderString text = {0};
    char* buffer = nullptr;

    errno = 0;
    FILE* f = fopen(file_path, "r");
    if (f == nullptr) goto fail;

    errno = 0;
    if (0 != fseek(f, 0, SEEK_END)) goto fail;

    errno = 0;
    int64_t where = ftell(f);
    if (where < 0) goto fail;

    errno = 0;
    if (0 != fseek(f, 0, SEEK_SET)) goto fail;

    size_t file_size = (size_t) where;
    size_t buffer_size = file_size + 1;

    buffer = malloc(buffer_size);
    cinderAssert(buffer != nullptr);

    errno = 0;
    size_t nread = fread(buffer, 1, file_size, f);
    if (ferror(f)) goto fail;

    cinderAssert(nread < buffer_size);
    memset(buffer + nread, 0, buffer_size - nread);

success:;
    text = (CinderString) {
        .data = buffer,
        .count = file_size,
    };
    *out_text = text;

    errno = 0;
    result = true;

fail:;
    if (f != nullptr) fclose(f);
    if (text.data == nullptr && buffer != nullptr) free(buffer);
    return result;
}


CinderString
cinderSource_GetName (const CinderSource* source)
{
    if (source == nullptr) return (CinderString) {0};
    return source->name;
}


CinderString
cinderSource_GetText (const CinderSource* source)
{
    if (source == nullptr) return (CinderString) {0};
    return source->text;
}


/*
CinderSource*
cinderSource_Create (const char* name, const char* text)
{
    CinderSource* result = malloc(sizeof(*result));
    cinderAssert(result != nullptr);
    *result = (CinderSource) {
        .name = cinderString(name),
        .text = cinderString(text),
    };
    return result;
}


CinderSource*
cinderSource_CreateFromFile (const char* file_path)
{
    CinderSource* result = nullptr;
    char* buffer = nullptr;

    errno = 0;
    FILE* f = fopen(file_path, "r");
    if (f == nullptr) goto fail;

    errno = 0;
    if (0 != fseek(f, 0, SEEK_END)) goto fail;

    errno = 0;
    int64_t where = ftell(f);
    if (where < 0) goto fail;

    errno = 0;
    if (0 != fseek(f, 0, SEEK_SET)) goto fail;

    size_t file_size = (size_t) where;
    size_t buffer_size = file_size + 1;

    buffer = malloc(buffer_size);
    cinderAssert(buffer != nullptr);

    errno = 0;
    size_t nread = fread(buffer, 1, file_size, f);
    if (ferror(f)) goto fail;

    cinderAssert(nread < buffer_size);
    memset(buffer + nread, 0, buffer_size - nread);

    CinderString text = {
        .data = buffer,
        .count = file_size,
    };

success:;
    result = malloc(sizeof(*result));
    cinderAssert(result != nullptr);

    *result = (CinderSource) {
        .name = cinderString(file_path),
        .text = text,
    };

    errno = 0;

fail:;
    if (f != nullptr) fclose(f);
    if (result == nullptr && buffer != nullptr) free(buffer);
    return result;
}


void
cinderSource_Destroy (CinderSource* source)
{
    if (source == nullptr || source->manager != nullptr) return;
    free(source);
}
*/
