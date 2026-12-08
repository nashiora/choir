#include <stddefer.h>
#include <stdio.h>

#include <choir/Support.h>
#include <choir/Core.h>

typedef struct ChoirBinaries {
    ChoirAllocatorRef allocator;
    ChoirBinaryRef* data;
    size_t capacity, count;
} ChoirBinaries;

static void
_deallocNestedBinaries(ChoirBinaries* binaries) {
    defer choirDa_Dealloc(binaries);
    for (size_t i = 0; i < binaries->count; i++) {
        ChoirBinaryRef binary = binaries->data[i];
        ChoirMemoryBufferRef buffer = choirBinary_GetMemoryBuffer(binary);
        choirMemoryBuffer_Destroy(buffer);
        choirBinary_Destroy(binary);
    }
}

int
main (int argc, char** argv)
{
    ChoirMemoryBufferRef archive_buffer = choirMemoryBuffer_Create(nullptr);
    if (!choirMemoryBuffer_SetFromFileContents(archive_buffer, "build/choir.lib")) {
        fprintf(stderr, "failed to load archive file to memory buffer\n");
        return 1;
    }

    ChoirBinaryRef archive = choirBinary_Create(nullptr, archive_buffer);
    if (archive == nullptr) {
        fprintf(stderr, "failed to create binary file from memory buffer\n");
        return 1;
    }

    ChoirBinaryKind kind = choirBinary_GetKind(archive);
    if (kind != CHOIR_BINARY_ARCHIVE) {
        fprintf(stderr, "binary file was not detected as an archive (was %d instead)\n", kind);
        return 1;
    }

    ChoirBinaries objects = {0};
    defer _deallocNestedBinaries(&objects);

    ChoirArchiveChildIteratorRef archive_iterator = choirBinary_GetArchiveChildIterator(archive);
    defer choirArchiveChildIterator_Destroy(archive_iterator);
    while (!choirBinary_IsArchiveChildIteratorAtEnd(archive, archive_iterator)) {
        ChoirString name = choirArchiveChildIterator_GetChildName(archive_iterator);
        size_t size = choirArchiveChildIterator_GetChildSize(archive_iterator);
        void* data = choirArchiveChildIterator_GetChildData(archive_iterator);

        ChoirMemoryBufferRef object_buffer = choirMemoryBuffer_Create(nullptr);
        choirMemoryBuffer_SetFromUserData(object_buffer, data, size, CHOIR_FALSE);
        ChoirBinaryRef object = choirBinary_Create(nullptr, object_buffer);
        choirDa_Push(&objects, object);

        fprintf(stderr, "archive entry:\n  name = \"" CHOIR_STR_FMT "\"\n  size = %zu\n  data = %p\n  kind = %d\n", CHOIR_STR_ARG(name), size, data, choirBinary_GetKind(object));

        choirArchiveChildIterator_MoveToNext(archive_iterator);
    }

    return 0;
}
