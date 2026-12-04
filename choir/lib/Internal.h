#ifndef CHOIR__INTERNAL_H_
#define CHOIR__INTERNAL_H_


#include <stdcountof.h>

#include <choir/API.h>
#include <choir/COFF.h>
#include <choir/Core.h>
#include <choir/ELF.h>
#include <choir/Result.h>
#include <choir/Source.h>
#include <choir/Support.h>
#include <choir/Target.h>


static ChoirString _choirArchStrings[] = {
#define CHOIR_TARGET_ARCH(Id, Name, PointerBits)  [CHOIR_TARGET_ARCH_##Id] = CHOIR_STR_CONST(Name),
#include <choir/TargetInfoX.h>
};

static uint32_t _choirArchPointerSizeInBits[] = {
#define CHOIR_TARGET_ARCH(Id, Name, PointerBits)  [CHOIR_TARGET_ARCH_##Id] = PointerBits,
#include <choir/TargetInfoX.h>
};

static ChoirString _choirSubArchStrings[] = {
#define CHOIR_TARGET_SUBARCH(Id, Name)  [CHOIR_TARGET_SUBARCH_##Id] = CHOIR_STR_CONST(Name),
#include <choir/TargetInfoX.h>
};

static ChoirString _choirVendorStrings[] = {
#define CHOIR_TARGET_VENDOR(Id, Name)  [CHOIR_TARGET_VENDOR_##Id] = CHOIR_STR_CONST(Name),
#include <choir/TargetInfoX.h>
};

static ChoirString _choirOSStrings[] = {
#define CHOIR_TARGET_OS(Id, Name)  [CHOIR_TARGET_OS_##Id] = CHOIR_STR_CONST(Name),
#include <choir/TargetInfoX.h>
};

static ChoirString _choirEnvStrings[] = {
#define CHOIR_TARGET_ENV(Id, Name)  [CHOIR_TARGET_ENV_##Id] = CHOIR_STR_CONST(Name),
#include <choir/TargetInfoX.h>
};

static ChoirString _choirObjStrings[] = {
#define CHOIR_TARGET_OBJ(Id, Name)  [CHOIR_TARGET_OBJ_##Id] = CHOIR_STR_CONST(Name),
#include <choir/TargetInfoX.h>
};


struct ChoirDString {
    const ChoirAllocator* allocator;
    char* data;
    size_t count;
    size_t capacity;
};


typedef struct ChoirArenaBlock {
    struct ChoirArenaBlock* next;
    void* memory;
    size_t allocated;
    size_t capacity;
} ChoirArenaBlock;

struct ChoirArena {
    const ChoirAllocator* allocator;
    ChoirArenaBlock* blocks;
    size_t block_size;
};


struct ChoirTarget {
};


struct ChoirSource {
    ChoirSourceManager* manager;
    ChoirString name;
    ChoirString text;
};


typedef struct ChoirSources {
    const ChoirAllocator* allocator;
    ChoirSource** data;
    size_t count, capacity;
} ChoirSources;

struct ChoirSourceManager {
    const ChoirAllocator* allocator;
    ChoirSources sources;
    ChoirArena* source_arena;
    ChoirArena* text_arena;
};


struct ChoirDiagnostics {
    const ChoirAllocator* allocator;
    ChoirBool diag_use_color;
    ChoirDiagnosticLocationFormat diag_loc_format;
};


typedef struct ChoirModules {
    const ChoirAllocator* allocator;
    ChoirModule** data;
    size_t count, capacity;
} ChoirModules;

struct ChoirContext {
    const ChoirAllocator* allocator;
    ChoirArena* string_arena;
    ChoirArena* handle_arena;
    ChoirModules modules;
    ChoirType* type_void;
    ChoirType* type_int_common[4];
};


struct ChoirModule {
    ChoirContext* context;
    ChoirString name;
};


struct ChoirType {
    ChoirTypeKind kind;
    uint32_t bit_width;
};


ChoirResult CHAPI_CALL  _choirReadFileText(ChoirString* out_text, const char* file_path);

void        CHAPI_CALL  _choirModule_Deinit (ChoirModule* module);

ChoirType*  CHAPI_CALL  _choirType_Create   (ChoirContext* context, ChoirTypeKind kind);
void        CHAPI_CALL  _choirType_Deinit   (ChoirType* type);


static inline size_t
_choirValidateAlignment(size_t alignment)
{
    size_t result = alignment - 1;
    result |= result >> 1;
    result |= result >> 2;
    result |= result >> 4;
    result |= result >> 8;
    result |= result >> 16;
    result |= result >> 32;
    return result + 1;
}


static inline size_t
_choirAlign(size_t size, size_t alignment)
{
    return size + ((alignment - (size % alignment)) % alignment);
}


static inline ChoirTargetArchKind
_choirTriple_ParseArch (ChoirString arch)
{
    for (size_t i = 0; i < countof(_choirArchStrings); i++) {
        ChoirString check = _choirArchStrings[i];
        if (choirString_Equals(arch, check)) {
            return (ChoirTargetArchKind) i;
        }
    }

    return CHOIR_TARGET_ARCH_UNKNOWN;
}


static inline ChoirTargetVendorKind
_choirTriple_ParseVendor (ChoirString vendor)
{
    for (size_t i = 0; i < countof(_choirVendorStrings); i++) {
        ChoirString check = _choirVendorStrings[i];
        if (choirString_Equals(vendor, check)) {
            return (ChoirTargetVendorKind) i;
        }
    }

    return CHOIR_TARGET_VENDOR_UNKNOWN;
}


static inline ChoirTargetOSKind
_choirTriple_ParseOS (ChoirString os)
{
    for (size_t i = 0; i < countof(_choirOSStrings); i++) {
        ChoirString check = _choirOSStrings[i];
        if (choirString_Equals(os, check)) {
            return (ChoirTargetOSKind) i;
        }
    }

    return CHOIR_TARGET_OS_UNKNOWN;
}


static inline ChoirTargetEnvKind
_choirTriple_ParseEnvironment (ChoirString env)
{
    for (size_t i = 0; i < countof(_choirEnvStrings); i++) {
        ChoirString check = _choirEnvStrings[i];
        if (choirString_Equals(env, check)) {
            return (ChoirTargetEnvKind) i;
        }
    }

    return CHOIR_TARGET_ENV_UNKNOWN;
}


static inline ChoirTargetObjKind
_choirTriple_ParseObjectFormat (ChoirString obj)
{
    for (size_t i = 0; i < countof(_choirObjStrings); i++) {
        ChoirString check = _choirObjStrings[i];
        if (choirString_Equals(obj, check)) {
            return (ChoirTargetObjKind) i;
        }
    }

    return CHOIR_TARGET_OBJ_UNKNOWN;
}


#endif /* CHOIR__INTERNAL_H_ */
