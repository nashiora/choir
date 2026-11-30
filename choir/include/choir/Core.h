#ifndef CHOIR__CORE_H_
#define CHOIR__CORE_H_


#include "API.h"
#include "Result.h"
#include "Support.h"
#include "Source.h"


typedef struct ChoirDiagnostics ChoirDiagnostics;
typedef struct ChoirContext ChoirContext;
typedef struct ChoirModule ChoirModule;
typedef struct ChoirType ChoirType;
typedef struct ChoirValue ChoirValue;
typedef struct ChoirGlobal ChoirGlobal;
typedef struct ChoirFunction ChoirFunction;
typedef struct ChoirBlock ChoirBlock;
typedef struct ChoirInstruction ChoirInstruction;
typedef struct ChoirConstant ChoirConstant;


typedef enum ChoirDiagnosticKind {
    CHOIR_DIAG_IGNORED,
    CHOIR_DIAG_NOTE,
    CHOIR_DIAG_WARNING,
    CHOIR_DIAG_ERROR,
    CHOIR_DIAG_FATAL,
} ChoirDiagnosticKind;

typedef enum ChoirDiagnosticLocationFormat {
    CHOIR_DIAG_LOC_COLON_LINE,
    CHOIR_DIAG_LOC_COLON_LINE_COLUMN,
    CHOIR_DIAG_LOC_PAREN_LINE,
    CHOIR_DIAG_LOC_PAREN_LINE_COLUMN,
    CHOIR_DIAG_LOC_OFFSET,
    CHOIR_DIAG_LOC_OFFSET_LENGTH,
} ChoirDiagnosticLocationFormat;

typedef enum ChoirTypeKind {
    CHOIR_TYPE_VOID,
    CHOIR_TYPE_POINTER,
    CHOIR_TYPE_INTEGER,
    CHOIR_TYPE_FLOATING,
} ChoirTypeKind;


CHAPI_ATTR const char*       CHAPI_CALL  choirLibraryVersionString (CHAPI_VOID);

CHAPI_ATTR ChoirDiagnostics* CHAPI_CALL  choirDiagnostics_Create   (const ChoirAllocator* allocator);
CHAPI_ATTR void              CHAPI_CALL  choirDiagnostics_Destroy  (ChoirDiagnostics* diags);
CHAPI_ATTR void                          choirDiag_Issue           (ChoirDiagnostics* diags, ChoirDiagnosticKind kind, ChoirLocation location, const char* format, ...);

CHAPI_ATTR ChoirResult       CHAPI_CALL  choirContext_Create       (const ChoirAllocator* allocator, ChoirContext** out_context);
CHAPI_ATTR void              CHAPI_CALL  choirContext_Destroy      (ChoirContext* context);

CHAPI_ATTR ChoirResult       CHAPI_CALL  choirModule_Create        (ChoirContext* context, const char* module_name, ChoirModule** out_module);
CHAPI_ATTR ChoirString       CHAPI_CALL  choirModule_GetName       (ChoirModule* module);

// CHAPI_ATTR uint32_t          CHAPI_CALL  choirType_GetSize       (ChoirType* type, ChoirTarget* target);
CHAPI_ATTR uint32_t          CHAPI_CALL  choirType_GetSizeInBits   (ChoirType* type);
CHAPI_ATTR ChoirType*        CHAPI_CALL  choirVoidType             (ChoirContext* context);
CHAPI_ATTR ChoirType*        CHAPI_CALL  choirPointerType          (ChoirContext* context);
CHAPI_ATTR ChoirType*        CHAPI_CALL  choirIntType              (ChoirContext* context, uint32_t bit_count);
CHAPI_ATTR ChoirType*        CHAPI_CALL  choirInt8Type             (ChoirContext* context);
CHAPI_ATTR ChoirType*        CHAPI_CALL  choirInt16Type            (ChoirContext* context);
CHAPI_ATTR ChoirType*        CHAPI_CALL  choirInt32Type            (ChoirContext* context);
CHAPI_ATTR ChoirType*        CHAPI_CALL  choirInt64Type            (ChoirContext* context);


#endif /* CHOIR__CORE_H_ */
