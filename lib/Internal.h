#ifndef CHOIR__INTERNAL_H_
#define CHOIR__INTERNAL_H_


#include <choir/API.h>
#include <choir/Enums.h>
#include <choir/Opaque.h>

#include <choir/Support.h>
#include <choir/Core.h>

static const char CHOIR_BINARY_MAGIC_ARCHIVE[]      = { '!', '<', 'a', 'r', 'c', 'h', '>', 0x0A };
static const char CHOIR_BINARY_MAGIC_IR[]           = { 0x69, '!', 'C', 'H', 'O', 'I', 'R', 0x69 };
static const char CHOIR_BINARY_MAGIC_COFF_I386[]    = { 0x4C, 0x01 };
static const char CHOIR_BINARY_MAGIC_COFF_AMD64[]   = { 0x64, 0x86 };
static const char CHOIR_BINARY_MAGIC_COFF_ITANIUM[] = { 0x00, 0x02 };
static const char CHOIR_BINARY_MAGIC_ELF32L[]       = { 0x7F, 'E', 'L', 'F', 1, 1 };
static const char CHOIR_BINARY_MAGIC_ELF32B[]       = { 0x7F, 'E', 'L', 'F', 1, 2 };
static const char CHOIR_BINARY_MAGIC_ELF64L[]       = { 0x7F, 'E', 'L', 'F', 2, 1 };
static const char CHOIR_BINARY_MAGIC_ELF64B[]       = { 0x7F, 'E', 'L', 'F', 2, 2 };

typedef union ChoirArenaAllocHeader {
    max_align_t _align;
    struct {
        size_t size;
    };
} ChoirArenaAllocHeader;

typedef struct ChoirArenaPage {
    struct ChoirArenaPage* next;
    void* data;
    size_t size, allocated;
} ChoirArenaPage;

struct ChoirOpaqueArena {
    ChoirAllocatorRef allocator;
    ChoirArenaPage* pages;
    size_t page_size;
};

struct ChoirOpaqueMemoryBuffer {
    ChoirAllocatorRef allocator;
    void* data;
    size_t size;
};

typedef struct ChoirArchiveHeader {
	char name[16];
	char date[12];
	char uid[6];
	char gid[6];
	char mode[8];
	char size[10];
	char fmag[2];
} ChoirArchiveHeader;

typedef struct ChoirArchiveEntry {
    struct ChoirArchiveEntry* next;
	ChoirString name;
	uint64_t date;
	uint64_t uid;
	uint64_t gid;
	uint64_t mode;
	size_t size;
	char* data;
} ChoirArchiveEntry;

#define CHOIR_BINARY_HEADER_FIELDS() \
	ChoirAllocatorRef allocator; \
    ChoirBinaryKind kind; \
    ChoirMemoryBufferRef buffer

typedef struct ChoirArchive {
    CHOIR_BINARY_HEADER_FIELDS();
    ChoirArchiveEntry* entries;
	char* symbol_table;
	size_t symbol_table_size;
} ChoirArchive;

struct ChoirOpaqueBinary {
    union {
        struct {
            CHOIR_BINARY_HEADER_FIELDS();
        };
        ChoirArchive archive;
    };
};

void  _choirBinary_InitArchive   (ChoirBinaryRef binary);
void  _choirBinary_DeinitArchive (ChoirBinaryRef binary);
void  _choirBinary_InitChoirIR   (ChoirBinaryRef binary);
void  _choirBinary_DeinitChoirIR (ChoirBinaryRef binary);
void  _choirBinary_InitCOFF      (ChoirBinaryRef binary);
void  _choirBinary_DeinitCOFF    (ChoirBinaryRef binary);
void  _choirBinary_InitELF       (ChoirBinaryRef binary);
void  _choirBinary_DeinitELF     (ChoirBinaryRef binary);


#endif /* CHOIR__INTERNAL_H_ */
