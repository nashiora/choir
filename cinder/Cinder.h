#ifndef CINDER__INTERNAL_H_
#define CINDER__INTERNAL_H_


#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>


#define CINDER_STR_FMT  "%.*s"
#define CINDER_STR_ARG(Str)  (int) (Str).count, (Str).data

#define CINDER_STR_EMPTY       ((CinderString) { 0 })
#define CINDER_STR_CONST(Lit)  ((CinderString) { .data = "" Lit "", .count = sizeof(Lit) - 1 })

#define CINDER_STR_SLICE_MAX   ((size_t) -1)


#define cinderAssert(Condition)                ((Condition) ? (void) 0 : _cinderAssert_TriggerImpl(__FILE__, __LINE__, __func__, #Condition, "Assertion failed"))
#define cinderAssertM(Condition, Message)      ((Condition) ? (void) 0 : _cinderAssert_TriggerImpl(__FILE__, __LINE__, __func__, #Condition, Message))
#define cinderAssertF(Condition, Format, ...)  ((Condition) ? (void) 0 : _cinderAssert_TriggerImpl(__FILE__, __LINE__, __func__, #Condition, "" Format "", __VA_ARGS__))

#define cinderDa_Push(DynArr, Elem)              (cinderAssert((DynArr) != NULL), _cinderDynamicArray_EnsureCapcity(&(DynArr)->allocator, (void**) &(DynArr)->data, &(DynArr)->capacity, sizeof(*(DynArr)->data), (DynArr)->count + 1), (DynArr)->data[(DynArr)->count++] = (Elem))
#define cinderDa_PushMany(DynArr, Elems, Count)  (cinderAssert((DynArr) != NULL), _cinderDynamicArray_EnsureCapcity(&(DynArr)->allocator, (void**) &(DynArr)->data, &(DynArr)->capacity, sizeof(*(DynArr)->data), (DynArr)->count + (Count)), memcpy((DynArr)->data + (DynArr)->count, (Elems), (Count) * (sizeof(*(DynArr)->data))), (DynArr)->count += (Count))
#define cinderDa_Dealloc(DynArr)                 (cinderAssert((DynArr) != NULL), (DynArr)->allocator == NULL || cinderDealloc((DynArr)->allocator, (DynArr)->data), (DynArr)->data = NULL, (DynArr)->capacity = 0, (DynArr)->count = 0)


#define SHIFT()  (argc <= 0 ? CINDER_STR_EMPTY : (argc--, cinderString(*argv++)))


typedef uint64_t CinderId;

typedef struct CinderArena CinderArena;
typedef struct CinderSource CinderSource;
typedef struct CinderSourceManager CinderSourceManager;
typedef struct CinderDiagnostics CinderDiagnostics;
typedef struct CinderTranslationUnit CinderTranslationUnit;
typedef struct CinderToken CinderToken;
typedef struct CinderTarget CinderTarget;


typedef struct CinderAllocator {
    void* userdata;
    void* (*alloc_function) (void* userdata, void* memory, size_t old_size, size_t new_size, size_t alignment);
} CinderAllocator;


typedef struct CinderString {
    const char* data;
    size_t count;
} CinderString;

typedef struct CinderStrings {
    const CinderAllocator* allocator;
    CinderString* data;
    size_t count, capacity;
} CinderStrings;

typedef struct CinderDString {
    const CinderAllocator* allocator;
    char* data;
    size_t count, capacity;
} CinderDString;


typedef struct CinderArenaBlock {
    struct CinderArenaBlock* next;
    void* memory;
    size_t allocated;
    size_t capacity;
} CinderArenaBlock;

struct CinderArena {
    const CinderAllocator* allocator;
    CinderArenaBlock* blocks;
    size_t block_size;
};


typedef enum CinderTargetArchKind {
#define CINDER_TARGET_ARCH(Id, Name, PointerBits)  CINDER_TARGET_ARCH_##Id,
#include "TargetInfoX.h"
} CinderTargetArchKind;

typedef enum CinderTargetSubArchKind {
#define CINDER_TARGET_SUBARCH(Id, Name)  CINDER_TARGET_SUBARCH_##Id,
#include "TargetInfoX.h"
} CinderTargetSubArchKind;

typedef enum CinderTargetVendorKind {
#define CINDER_TARGET_VENDOR(Id, Name)  CINDER_TARGET_VENDOR_##Id,
#include "TargetInfoX.h"
} CinderTargetVendorKind;

typedef enum CinderTargetOSKind {
#define CINDER_TARGET_OS(Id, Name)  CINDER_TARGET_OS_##Id,
#include "TargetInfoX.h"
} CinderTargetOSKind;

typedef enum CinderTargetEnvKind {
#define CINDER_TARGET_ENV(Id, Name)  CINDER_TARGET_ENV_##Id,
#include "TargetInfoX.h"
} CinderTargetEnvKind;

typedef enum CinderTargetObjKind {
#define CINDER_TARGET_OBJ(Id, Name)  CINDER_TARGET_OBJ_##Id,
#include "TargetInfoX.h"
} CinderTargetObjKind;

typedef struct CinderTriple {
    CinderString data, normal_pieces[6];
    CinderTargetArchKind arch;
    CinderTargetSubArchKind subarch;
    CinderTargetVendorKind vendor;
    CinderTargetOSKind os;
    CinderTargetEnvKind env;
    CinderTargetObjKind obj;
} CinderTriple;

struct CinderTarget {
};


struct CinderSource {
    CinderSourceManager* manager;
    CinderString name;
    CinderString text;
};


typedef struct CinderSources {
    const CinderAllocator* allocator;
    CinderSource** data;
    size_t count, capacity;
} CinderSources;

struct CinderSourceManager {
    const CinderAllocator* allocator;
    CinderSources sources;
    CinderArena* source_arena;
    CinderArena* text_arena;
};


typedef struct CinderLocation {
    const CinderSource* source;
    size_t offset;
    size_t length;
} CinderLocation;

typedef struct CinderLocationInfo {
    const CinderSource* source;
    size_t offset;
    size_t length;
    uint64_t line;
    uint64_t column;
    CinderString line_text;
} CinderLocationInfo;


typedef enum CinderDiagnosticKind {
    CINDER_DIAG_IGNORED,
    CINDER_DIAG_NOTE,
    CINDER_DIAG_WARNING,
    CINDER_DIAG_ERROR,
    CINDER_DIAG_FATAL,
} CinderDiagnosticKind;

typedef enum CinderDiagnosticLocationFormat {
    CINDER_DIAG_LOC_COLON_LINE,
    CINDER_DIAG_LOC_COLON_LINE_COLUMN,
    CINDER_DIAG_LOC_PAREN_LINE,
    CINDER_DIAG_LOC_PAREN_LINE_COLUMN,
    CINDER_DIAG_LOC_OFFSET,
    CINDER_DIAG_LOC_OFFSET_LENGTH,
} CinderDiagnosticLocationFormat;


struct CinderDiagnostics {
    const CinderAllocator* allocator;
    bool diag_use_color;
    CinderDiagnosticLocationFormat diag_loc_format;
};


struct CinderTranslationUnit {
    const CinderAllocator* allocator;

    CinderDiagnostics* diags;

    CinderStrings interned_idents;
    CinderArena* ident_arena;

    CinderStrings interned_strings;
    CinderArena* string_arena;

    CinderArena* token_arena;
};


typedef enum CinderTokenKind {
#define CINDER_TOKEN(Id)  CINDER_TOKEN_##Id,
#include "TokenKindX.h"
} CinderTokenKind;

struct CinderToken {
    CinderToken* next;
    CinderTokenKind kind;
    CinderLocation location;
    union {
        uint64_t const_integer;
        double const_floating;
        CinderString const_string;
        uint32_t const_char;
    };
};


typedef struct CinderDriverCCompilerArgs {
    CinderString invoked_as;
} CinderDriverCCompilerArgs;

typedef struct CinderDriverModuleCompilerArgs {
    CinderString invoked_as;
} CinderDriverModuleCompilerArgs;

typedef struct CinderDriverBuildToolArgs {
    CinderString invoked_as;
} CinderDriverBuildToolArgs;


static inline size_t
_cinderValidateAlignment(size_t alignment)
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
_cinderAlign(size_t size, size_t alignment)
{
    return size + ((alignment - (size % alignment)) % alignment);
}



void                              _cinderAssert_TriggerImpl         (const char* file_name, int line_no, const char* function_name, const char* condition, const char* format, ...);
void                   _cinderDynamicArray_EnsureCapcity (const CinderAllocator** allocator_ptr, void** data_ptr, size_t* capacity_ptr, size_t element_size, size_t min_capacity);


const CinderAllocator*  cinderLibCAllocator        ();
void*                   cinderAlloc                (const CinderAllocator* allocator, size_t size);
void*                   cinderRealloc              (const CinderAllocator* allocator, void* memory, size_t size);
void*                   cinderDealloc              (const CinderAllocator* allocator, void* memory);

CinderString            cinderString               (const char* cstring);
CinderString            cinderString_FromData      (const char* data, size_t count);
bool              cinderString_Equals        (CinderString a, CinderString b);
bool              cinderString_EqualsCString (CinderString a, const char* b);
CinderString            cinderString_Slice         (CinderString string, size_t offset, size_t length);
size_t                  cinderString_SplitInto     (CinderString string, char c, CinderString* pieces, size_t pieces_capacity);
CinderString            cinderString_TakeUntil     (CinderString* string, char c);

void                   cinderDString_Deinit       (CinderDString* dstring);
CinderString           cinderDString_AsString     (CinderDString* dstring);
size_t                 cinderDString_Append       (CinderDString* dstring, const char* cstring);
size_t                 cinderDString_AppendNull   (CinderDString* dstring);
size_t                 cinderDString_AppendChar   (CinderDString* dstring, char c);
size_t                 cinderDString_AppendString (CinderDString* dstring, CinderString string);

CinderArena*            cinderArena_Create         (const CinderAllocator* allocator, size_t block_size);
void                   cinderArena_Destroy        (CinderArena* arena);
void*                  cinderArena_Alloc          (CinderArena* arena, size_t size);
CinderString                       cinderArena_SPrintF        (CinderArena* arena, const char* format, ...);


CinderString            cinderLocation_GetSpelling            (CinderLocation location);
CinderLocationInfo      cinderLocation_SeekInfo               (CinderLocation location);

bool  _cinderReadFileText(CinderString* out_text, const char* file_path);
bool            cinderSourceManager_Create            (const CinderAllocator* allocator, CinderSourceManager** out_manager);
void                    cinderSourceManager_Destroy           (CinderSourceManager* manager);
bool            cinderSourceManager_GetSource         (CinderSourceManager* manager, const char* name, const char* text, CinderSource** out_source);
bool            cinderSourceManager_GetSourceFromFile (CinderSourceManager* manager, const char* file_path, CinderSource** out_source);

CinderDiagnostics*      cinderDiagnostics_Create             (const CinderAllocator* allocator);
void                    cinderDiagnostics_Destroy            (CinderDiagnostics* diags);
void                    cinderDiag_Issue                     (CinderDiagnostics* diags, CinderDiagnosticKind kind, CinderLocation location, const char* format, ...);

CinderTranslationUnit*  cinderTranslationUnit_Create         (const CinderAllocator* allocator);
void                    cinderTranslationUnit_Destroy        (CinderTranslationUnit* unit);
CinderDiagnostics*      cinderTranslationUnit_GetDiagnostics (CinderTranslationUnit* unit);

const char*             cinderTokenKind_GetName              (CinderTokenKind kind);

CinderString            cinderToken_GetSpelling              (const CinderToken* tok);
bool              cinderToken_SpellingEquals           (const CinderToken* tok, const char* spelling);
bool              cinderToken_IsIdentifierSpelling     (const CinderToken* tok, const char* spelling);
bool              cinderToken_IsKeywordSpelling        (const CinderToken* tok, const char* spelling);
bool              cinderToken_IsPunctuatorSpelling     (const CinderToken* tok, const char* spelling);

CinderToken*            cinderTokenizeSource                 (CinderTranslationUnit* unit, const CinderSource* source);

bool                    cinderDriver_CCompiler               (const CinderDriverCCompilerArgs* args);

bool                    cinderDriver_ParseModuleCompilerArgs (CinderDriverModuleCompilerArgs* args, int argc, char** argv);
bool                    cinderDriver_ModuleCompiler          (const CinderDriverModuleCompilerArgs* args);

bool                    cinderDriver_BuildTool               (const CinderDriverBuildToolArgs* args);

uint32_t     cinderTargetArch_GetPointerBitWidth (CinderTargetArchKind arch);
CinderString  cinderTargetArch_GetName            (CinderTargetArchKind arch);
CinderString  cinderTargetSubArch_GetName         (CinderTargetSubArchKind subarch);
CinderString  cinderTargetVendor_GetName          (CinderTargetVendorKind vendor);
CinderString  cinderTargetOS_GetName              (CinderTargetOSKind os);
CinderString  cinderTargetEnv_GetName             (CinderTargetEnvKind env);
CinderString  cinderTargetObj_GetName             (CinderTargetObjKind obj);

bool  cinderTriple_DefaultForHost         (CinderTriple* out_triple);
bool  cinderTriple_Parse                  (const char* data, CinderTriple* out_triple);
bool    cinderTriple_Equals                 (const CinderTriple* a, const CinderTriple* b);
size_t       cinderTriple_FormatNormalForm       (CinderDString* dstring, const CinderTriple* triple);
CinderString  cinderTriple_GetComponent           (const CinderTriple* triple, int n);

/* and all the 'wrapper' diagnostic calls can go down here at the bottom. */

void  cinderDiag_UnexpectedCharacterInSource   (CinderTranslationUnit* unit, CinderToken* tok, int32_t c);
void  cinderDiag_UnfinishedBlockComment        (CinderTranslationUnit* unit, CinderToken* tok, uint32_t nesting);
// void  cinderDiag_TooManyRomanDigitsInARow      (CinderTranslationUnit* unit, CinderToken* tok, char digit_char);
void  cinderDiag_RomanNumeralDigitsOutOfOrder  (CinderTranslationUnit* unit, CinderToken* tok, int32_t prev_digit, int32_t next_digit);
void  cinderDiag_ExtraCharactersInRomanNumeral (CinderTranslationUnit* unit, CinderToken* tok, int32_t c);
void  cinderDiag_InvalidRadixForNumber         (CinderTranslationUnit* unit, CinderToken* tok, uint64_t radix);
void  cinderDiag_InvalidDigitInRadix           (CinderTranslationUnit* unit, CinderToken* tok, int32_t c, uint64_t radix);
void  cinderDiag_TrailingUnderscoreInNumber    (CinderTranslationUnit* unit, CinderToken* tok);


#endif /* CINDER__INTERNAL_H_ */
