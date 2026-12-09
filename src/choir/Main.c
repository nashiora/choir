#include <stdcountof.h>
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

static int
_readLibraryFile ()
{
#if defined(_WIN32)
    const char* libfile = "build-win32/choir.lib";
#else
    const char* libfile = "build-linux/libchoir.a";
#endif

    ChoirMemoryBufferRef archive_buffer = choirMemoryBuffer_Create(nullptr);
    defer choirMemoryBuffer_Destroy(archive_buffer);
    if (!choirMemoryBuffer_SetFromFileContents(archive_buffer, libfile)) {
        fprintf(stderr, "failed to load archive file to memory buffer\n");
        return 1;
    }

    ChoirBinaryRef archive = choirBinary_Create(nullptr, archive_buffer);
    defer choirBinary_Destroy(archive);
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
        const void* data = choirArchiveChildIterator_GetChildData(archive_iterator);

        ChoirMemoryBufferRef object_buffer = choirMemoryBuffer_Create(nullptr);
        choirMemoryBuffer_SetFromUserData(object_buffer, data, size, CHOIR_FALSE);
        ChoirBinaryRef object = choirBinary_Create(nullptr, object_buffer);
        choirDa_Push(&objects, object);

        fprintf(stderr, "archive entry:\n  name = \"" CHOIR_STR_FMT "\"\n  size = %zu\n  data = %p\n  kind = %d\n", CHOIR_STR_ARG(name), size, data, choirBinary_GetKind(object));

        choirArchiveChildIterator_MoveToNext(archive_iterator);
    }

    return 0;
}

static int
_createModule (ChoirContextRef context, ChoirModuleRef* out_module)
{
    ChoirModuleRef module = choirModule_Create(context, "choir-test");
    *out_module = module;

    ChoirTypeRef type_int32 = choirTypeInteger(context, 32);
    ChoirTypeRef type_pointer = choirTypePointer(context);
    ChoirTypeRef parameter_types[] = { type_int32, type_pointer };
    ChoirTypeRef type_main = choirTypeFunction(context, &type_int32, 1, parameter_types, countof(parameter_types));

    ChoirFunctionRef main = choirModule_GetFunction(module, "main", type_main);
    choirAssert(main != nullptr); // we aren't being great at error handling, but this lets us know we *should* have gotten this far without error (since we treat nullptr/failure monadically and just pass on invalid state instead of trying to operate on it.)

    ChoirBuilderRef builder = choirBuilder_Create(context);
    defer choirBuilder_Destroy(builder);

    ChoirBlockRef block_entry = choirFunction_AppendBlock(main, "entry");
    // ChoirBlockRef block_entry = choirFunction_AppendBlockWithParameters(main, "entry", parameter_types, 2);
    choirBuilder_PositionAtEnd(builder, block_entry);
    choirBuildReturn1(builder, choirConstantInteger(context, type_int32, 69));

    return 0;
}

int
main (int argc, char** argv)
{
    ChoirContextRef context = choirContext_Create(nullptr);
    if (context == nullptr) {
        fprintf(stderr, "context could not be created\n");
        return 1;
    }

    ChoirModuleRef module;
    if (0 != _createModule(context, &module)) {
        return 1;
    }

    choirModule_Dump(module, true);

    if (0 != _readLibraryFile()) return 1;

    return 0;
}
