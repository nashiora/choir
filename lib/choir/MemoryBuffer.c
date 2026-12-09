#include <stddefer.h>
#include <stdio.h>
#include <string.h>

#include <choir/MemoryBuffer.h>

#include "Internal.h"

static void
_choirMemoryBuffer_Clear (ChoirMemoryBufferRef buffer)
{
    if (buffer->data != nullptr) {
        choirDealloc(buffer->allocator, buffer->data);
        buffer->data = nullptr;
        buffer->size = 0;
    }
}

CHOIR_API ChoirMemoryBufferRef
choirMemoryBuffer_Create (ChoirAllocatorRef allocator)
{
    if (allocator == nullptr) allocator = choirLibcAllocator();
    ChoirMemoryBufferRef buffer = choirAlloc(allocator, sizeof(*buffer));
    buffer->allocator = allocator;
    return buffer;
}

CHOIR_API void
choirMemoryBuffer_Destroy (ChoirMemoryBufferRef buffer)
{
    if (buffer == nullptr) return;
    ChoirAllocatorRef allocator = buffer->allocator;
    if (buffer->owns_data && buffer->data != nullptr) choirDealloc(allocator, buffer->data);
    *buffer = (struct ChoirOpaqueMemoryBuffer) {};
    choirDealloc(allocator, buffer);
}

CHOIR_API ChoirBool
choirMemoryBuffer_SetFromUserData (ChoirMemoryBufferRef buffer, const void* data, size_t size, ChoirBool assume_ownership)
{
    if (buffer == nullptr) return false;
    _choirMemoryBuffer_Clear(buffer);
    if (assume_ownership) {
        void* new_data = choirAlloc(buffer->allocator, size);
        if (new_data == nullptr) return false;
        (void) memcpy(new_data, data, size);
        data = new_data;
        buffer->owns_data = true;
    }
    buffer->data = (void*) data; // we're storing mutable data here, too, so we have to cast this BUT we are promising not to mutate it
    buffer->size = size;
    return true;
}

CHOIR_API ChoirBool
choirMemoryBuffer_SetFromFileContents (ChoirMemoryBufferRef buffer, const char* file_path)
{
    if (buffer == nullptr) return false;
    _choirMemoryBuffer_Clear(buffer);

    ChoirAllocatorRef allocator = buffer->allocator;
    void* data = nullptr;
    size_t size = 0;

    FILE* f = fopen(file_path, "rb");
    if (f == nullptr) return false;
    defer (void) fclose(f);

    if (0 != fseek(f, 0, SEEK_END)) return false;

    long cursor = ftell(f);
    if (cursor < 0) return false;

    if (0 != fseek(f, 0, SEEK_SET)) return false;

    size = (size_t) cursor;
    data = choirAlloc(allocator, size);
    if (data == nullptr) return false;

    if (size != fread(data, 1, size, f)) {
        choirDealloc(allocator, data);
        return false;
    }

    buffer->owns_data = true;
    buffer->data = data;
    buffer->size = size;
    return true;
}

CHOIR_API const void*
choirMemoryBuffer_GetData (ChoirMemoryBufferRef buffer)
{
    if (buffer == nullptr) return nullptr;
    return buffer->data;
}

CHOIR_API size_t
choirMemoryBuffer_GetSize (ChoirMemoryBufferRef buffer)
{
    if (buffer == nullptr) return 0;
    return buffer->size;
}
