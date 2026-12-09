#ifndef CHOIR__INTERNAL_H_
#define CHOIR__INTERNAL_H_


#include <stdcountof.h>
#include <stddefer.h>
#include <stdio.h>
#include <string.h>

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

typedef CHOIR_DA_TYPE(ChoirModuleRef)   ChoirModules;
typedef CHOIR_DA_TYPE(ChoirFunctionRef) ChoirFunctions;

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
    bool owns_data;
    void* data;
    size_t size;
};

struct ChoirOpaqueContext {
    ChoirAllocatorRef allocator;
    ChoirArenaRef handle_arena;
    ChoirArenaRef generic_arena;

    ChoirStrings interned_strings;
    ChoirStrings temp_names;
    ChoirModules modules;

    ChoirTypeRef type_void;
    ChoirTypeRef type_pointer;
    ChoirTypeRef type_single;
    ChoirTypeRef type_double;
    ChoirTypeRef type_integers[5];
};

struct ChoirOpaqueModule {
    ChoirContextRef context;
    ChoirString name;
    ChoirFunctions functions;
};

struct ChoirOpaqueValue {
    ChoirValueKind kind;
    union {
        ChoirConstantRef constant;
        ChoirGlobalRef global;
        ChoirFunctionRef function;
        struct {
            ChoirFunctionRef function;
            size_t parameter_index;
        } function_parameter;
        ChoirBlockRef block;
        struct {
            ChoirBlockRef block;
            size_t parameter_index;
        } block_parameter;
        struct {
            ChoirInstructionRef instruction;
            size_t result_index;
        } result;
    };
};

struct ChoirOpaqueConstant {
    ChoirConstantKind kind;
    ChoirTypeRef type;
    union {
        uint64_t integer;
        double floating;
        ChoirMemoryBufferRef buffer;
        struct {
            ChoirValueRef* element_values;
            size_t element_count;
        } array;
    };
};

struct ChoirOpaqueType {
    ChoirContextRef context;
    ChoirTypeKind kind;
    uint32_t size;
    uint32_t alignment;
    union {
        uint16_t integer_bit_width;
        struct {
            ChoirTypeRef* return_types;
            size_t return_count;
            ChoirTypeRef* parameter_types;
            size_t parameter_count;
        } function;
        struct {
            ChoirTypeRef* field_types;
            size_t field_count;
        } structure;
        struct {
            ChoirTypeRef element_type;
            size_t element_count;
        } array;
    };
};

struct ChoirOpaqueGlobal {
    ChoirContextRef context;
    ChoirValueRef value;
    ChoirTypeRef type;
    ChoirString name;
    ChoirValueRef initializer;
};

struct ChoirOpaqueFunction {
    ChoirContextRef context;
    ChoirValueRef value;
    ChoirString name;
    ChoirTypeRef type;
    ChoirString* parameter_names;
    ChoirValueRef* parameter_values;
    size_t return_count;
    size_t parameter_count;
    ChoirBlockRef head, tail; // linked list of blocks (for storage only, not execution order or reachability)
    size_t temporary_counter;
};

struct ChoirOpaqueBlock {
    ChoirContextRef context;
    ChoirFunctionRef function;
    ChoirBlockRef prev, next; // functions contain a linked list of blocks (they are not in this order)
    ChoirValueRef value;
    ChoirTypeRef* parameter_types;
    ChoirString* parameter_names;
    ChoirValueRef* parameter_values;
    size_t parameter_count;
    ChoirString name;
    ChoirInstructionRef head, tail; // linked list of instructions (for storage, yes, but in thise case also execution order)
};

struct ChoirOpaqueInstruction {
    ChoirContextRef context;
    ChoirInstructionKind kind;
    ChoirInstructionRef prev, next; // blocks contain a linked list of instructions
    ChoirTypeRef* result_types;
    ChoirString* result_names;
    ChoirValueRef* result_values;
    size_t result_count;
    ChoirBlockRef block;
    union {
        struct {
            ChoirValueRef* values;
            size_t count;
        } _return;
    };
};

struct ChoirOpaqueBuilder {
    ChoirContextRef context;
    ChoirFunctionRef function;
    ChoirBlockRef block;
    ChoirInstructionRef insert_after;
};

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

ChoirString    _choirContext_InternString (ChoirContextRef context, const char* string);

void           _choirModule_Deinit        (ChoirModuleRef module);

ChoirValueRef  _choirValue_Create         (ChoirContextRef context, ChoirValueKind kind);

void           _choirBinary_InitArchive   (ChoirBinaryRef binary);
void           _choirBinary_DeinitArchive (ChoirBinaryRef binary);
void           _choirBinary_InitChoirIR   (ChoirBinaryRef binary);
void           _choirBinary_DeinitChoirIR (ChoirBinaryRef binary);
void           _choirBinary_InitCOFF      (ChoirBinaryRef binary);
void           _choirBinary_DeinitCOFF    (ChoirBinaryRef binary);
void           _choirBinary_InitELF       (ChoirBinaryRef binary);
void           _choirBinary_DeinitELF     (ChoirBinaryRef binary);

static inline void*
_choirContext_CopyArray (ChoirContextRef context, const void* array_data, size_t array_count, size_t element_size)
{
    choirAssert(context != nullptr);
    choirAssert(array_data != nullptr);
    choirAssert(element_size > 0);
    if (array_count == 0) return nullptr;
    void* new_data = choirArena_Alloc(context->generic_arena, array_count * element_size);
    choirAssert(new_data != nullptr);
    (void) memcpy(new_data, array_data, array_count * element_size);
    return new_data;
}

static inline ChoirString
_choirContext_GetNextTempName (ChoirContextRef context, ChoirFunctionRef function)
{
    choirAssert(context != nullptr);
    choirAssert(function != nullptr);

    size_t temp_id = function->temporary_counter++;
    if (temp_id < context->temp_names.count) {
        return context->temp_names.data[temp_id];
    }

    ChoirString name = {};
    while (context->temp_names.count <= temp_id) {
        static char buffer[16] = {0};
        int digit_length = snprintf(buffer, countof(buffer), "%zu", context->temp_names.count);

        char* data = choirArena_Alloc(context->generic_arena, (size_t) digit_length + 1);
        memcpy(data, buffer, (size_t) digit_length);
        data[digit_length] = 0; // just in case

        name = choirString_FromData(data, (size_t) digit_length);
        choirDa_Push(&context->temp_names, name);
    }

    return name;
}


#endif /* CHOIR__INTERNAL_H_ */
