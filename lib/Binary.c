#include <stdio.h>

#include <stdcountof.h>
#include <string.h>

#include <choir/Binary.h>

#include "Internal.h"

static ChoirBinaryKind
_choirClassifyBinary (ChoirMemoryBufferRef buffer)
{
    static const struct {
        const void* data;
        size_t size;
        ChoirBinaryKind kind;
    } magics[] = {
        { CHOIR_BINARY_MAGIC_ARCHIVE, countof(CHOIR_BINARY_MAGIC_ARCHIVE), CHOIR_BINARY_ARCHIVE },
        { CHOIR_BINARY_MAGIC_IR, countof(CHOIR_BINARY_MAGIC_IR), CHOIR_BINARY_IR },
        { CHOIR_BINARY_MAGIC_COFF_AMD64, countof(CHOIR_BINARY_MAGIC_COFF_AMD64), CHOIR_BINARY_COFF },
        { CHOIR_BINARY_MAGIC_COFF_I386, countof(CHOIR_BINARY_MAGIC_COFF_I386), CHOIR_BINARY_COFF },
        { CHOIR_BINARY_MAGIC_COFF_ITANIUM, countof(CHOIR_BINARY_MAGIC_COFF_ITANIUM), CHOIR_BINARY_COFF },
        { CHOIR_BINARY_MAGIC_ELF32L, countof(CHOIR_BINARY_MAGIC_ELF32L), CHOIR_BINARY_ELF32L },
        { CHOIR_BINARY_MAGIC_ELF32B, countof(CHOIR_BINARY_MAGIC_ELF32B), CHOIR_BINARY_ELF32B },
        { CHOIR_BINARY_MAGIC_ELF64L, countof(CHOIR_BINARY_MAGIC_ELF64L), CHOIR_BINARY_ELF64L },
        { CHOIR_BINARY_MAGIC_ELF64B, countof(CHOIR_BINARY_MAGIC_ELF64B), CHOIR_BINARY_ELF64B },
    };

    for (size_t i = 0; i < countof(magics); i++) {
        if (magics[i].size > buffer->size) continue;
        if (0 == memcmp(magics[i].data, buffer->data, magics[i].size)) {
            return magics[i].kind;
        }
    }

    return CHOIR_BINARY_UNKNOWN;
}

CHOIR_API ChoirBinaryRef
choirBinary_Create (ChoirAllocatorRef allocator, ChoirMemoryBufferRef buffer)
{
    if (allocator == nullptr) allocator = choirLibcAllocator();
    ChoirBinaryRef binary = choirAlloc(allocator, sizeof(*binary));
    if (binary == nullptr) return nullptr;
    binary->allocator = allocator;
    binary->kind = _choirClassifyBinary(buffer);
    binary->buffer = buffer;
    switch (binary->kind) {
        default: choirAssertF(false, "Unhandled initialization for binary kind %d.", binary->kind); break;
        case CHOIR_BINARY_UNKNOWN:                                   break;
        case CHOIR_BINARY_ARCHIVE: _choirBinary_InitArchive(binary); break;
        case CHOIR_BINARY_IR:      _choirBinary_InitChoirIR(binary); break;
        case CHOIR_BINARY_COFF:    _choirBinary_InitCOFF(binary);    break;
        case CHOIR_BINARY_ELF32L:
        case CHOIR_BINARY_ELF32B:
        case CHOIR_BINARY_ELF64L:
        case CHOIR_BINARY_ELF64B:  _choirBinary_InitELF(binary);     break;
    }
    return binary;
}

CHOIR_API void
choirBinary_Destroy (ChoirBinaryRef binary)
{
    if (binary == nullptr) return;
    ChoirAllocatorRef allocator = binary->allocator;
    switch (binary->kind) {
        default: choirAssertF(false, "Unhandled deinitialization for binary kind %d.", binary->kind); break;
        case CHOIR_BINARY_UNKNOWN:                                     break;
        case CHOIR_BINARY_ARCHIVE: _choirBinary_DeinitArchive(binary); break;
        case CHOIR_BINARY_IR:      _choirBinary_DeinitChoirIR(binary); break;
        case CHOIR_BINARY_COFF:    _choirBinary_DeinitCOFF(binary);    break;
        case CHOIR_BINARY_ELF32L:
        case CHOIR_BINARY_ELF32B:
        case CHOIR_BINARY_ELF64L:
        case CHOIR_BINARY_ELF64B:  _choirBinary_DeinitELF(binary);     break;
    }
    *binary = (struct ChoirOpaqueBinary) {};
    choirDealloc(allocator, binary);
}

CHOIR_API ChoirBinaryKind
choirBinary_GetKind (ChoirBinaryRef binary)
{
    if (binary == nullptr) return CHOIR_BINARY_UNKNOWN;
    return binary->kind;
}

CHOIR_API ChoirMemoryBufferRef
choirBinary_GetMemoryBuffer (ChoirBinaryRef binary)
{
    if (binary == nullptr) return nullptr;
    return binary->buffer;
}
