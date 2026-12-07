#include <stddefer.h>
#include <stdio.h>

#include <choir/Support.h>
#include <choir/Core.h>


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

    ChoirArchiveChildIteratorRef archive_iterator = choirBinary_GetArchiveChildIterator(archive);
    defer choirArchiveChildIterator_Destroy(archive_iterator);
    while (!choirBinary_IsArchiveChildIteratorAtEnd(archive, archive_iterator)) {
        ChoirString name = choirArchiveChildIterator_GetChildName(archive_iterator);
        size_t size = choirArchiveChildIterator_GetChildSize(archive_iterator);
        fprintf(stderr, "archive entry:\n  name = \"" CHOIR_STR_FMT "\"\n  size = %zu\n", CHOIR_STR_ARG(name), size);
        choirArchiveChildIterator_MoveToNext(archive_iterator);
    }

    return 0;
}
