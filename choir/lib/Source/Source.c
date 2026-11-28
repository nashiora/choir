// TODO(local): remove libc assert.h
#include <assert.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <choir/API.h>
#include <choir/Source.h>
#include <choir/Support.h>

#include "Internal.h"


#if defined(_WIN32)
#  define ftell  _ftelli64
#endif


ChoirResult CHAPI_CALL
_choirReadFileText(ChoirString* out_text, const char* file_path)
{
    if (out_text == nullptr) return CHOIR_NULL_OUT_PARAMETER;

    ChoirResult result = CHOIR_ERROR;

    ChoirString text = {0};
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
    assert(buffer != nullptr);

    errno = 0;
    size_t nread = fread(buffer, 1, file_size, f);
    if (ferror(f)) goto fail;

    assert(nread < buffer_size);
    memset(buffer + nread, 0, buffer_size - nread);

success:;
    text = (ChoirString) {
        .data = buffer,
        .count = file_size,
    };
    *out_text = text;

    errno = 0;
    result = CHOIR_OK;

fail:;
    if (f != nullptr) fclose(f);
    if (text.data == nullptr && buffer != nullptr) free(buffer);
    return result;
}


CHAPI_ATTR ChoirString CHAPI_CALL
choirSource_GetName (const ChoirSource* source)
{
    if (source == nullptr) return (ChoirString) {0};
    return source->name;
}


CHAPI_ATTR ChoirString CHAPI_CALL
choirSource_GetText (const ChoirSource* source)
{
    if (source == nullptr) return (ChoirString) {0};
    return source->text;
}


/*
CHAPI_ATTR ChoirSource* CHAPI_CALL
choirSource_Create (const char* name, const char* text)
{
    ChoirSource* result = malloc(sizeof(*result));
    assert(result != nullptr);
    *result = (ChoirSource) {
        .name = choirString(name),
        .text = choirString(text),
    };
    return result;
}


CHAPI_ATTR ChoirSource* CHAPI_CALL
choirSource_CreateFromFile (const char* file_path)
{
    ChoirSource* result = nullptr;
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
    assert(buffer != nullptr);

    errno = 0;
    size_t nread = fread(buffer, 1, file_size, f);
    if (ferror(f)) goto fail;

    assert(nread < buffer_size);
    memset(buffer + nread, 0, buffer_size - nread);

    ChoirString text = {
        .data = buffer,
        .count = file_size,
    };

success:;
    result = malloc(sizeof(*result));
    assert(result != nullptr);

    *result = (ChoirSource) {
        .name = choirString(file_path),
        .text = text,
    };

    errno = 0;

fail:;
    if (f != nullptr) fclose(f);
    if (result == nullptr && buffer != nullptr) free(buffer);
    return result;
}


CHAPI_ATTR void CHAPI_CALL
choirSource_Destroy (ChoirSource* source)
{
    if (source == nullptr || source->manager != nullptr) return;
    free(source);
}
*/
