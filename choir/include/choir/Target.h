#ifndef CHOIR__TARGET_H_
#define CHOIR__TARGET_H_


#include "API.h"
#include "Result.h"
#include "Support.h"


typedef struct ChoirTarget ChoirTarget;


typedef enum ChoirTargetArchKind {
#define CHOIR_TARGET_ARCH(Id, Name, PointerBits)  CHOIR_TARGET_ARCH_##Id,
#include "TargetInfoX.h"
} ChoirTargetArchKind;

typedef enum ChoirTargetSubArchKind {
#define CHOIR_TARGET_SUBARCH(Id, Name)  CHOIR_TARGET_SUBARCH_##Id,
#include "TargetInfoX.h"
} ChoirTargetSubArchKind;

typedef enum ChoirTargetVendorKind {
#define CHOIR_TARGET_VENDOR(Id, Name)  CHOIR_TARGET_VENDOR_##Id,
#include "TargetInfoX.h"
} ChoirTargetVendorKind;

typedef enum ChoirTargetOSKind {
#define CHOIR_TARGET_OS(Id, Name)  CHOIR_TARGET_OS_##Id,
#include "TargetInfoX.h"
} ChoirTargetOSKind;

typedef enum ChoirTargetEnvKind {
#define CHOIR_TARGET_ENV(Id, Name)  CHOIR_TARGET_ENV_##Id,
#include "TargetInfoX.h"
} ChoirTargetEnvKind;

typedef enum ChoirTargetObjKind {
#define CHOIR_TARGET_OBJ(Id, Name)  CHOIR_TARGET_OBJ_##Id,
#include "TargetInfoX.h"
} ChoirTargetObjKind;

typedef struct ChoirTriple {
    ChoirString data, normal_pieces[6];
    ChoirTargetArchKind arch;
    ChoirTargetSubArchKind subarch;
    ChoirTargetVendorKind vendor;
    ChoirTargetOSKind os;
    ChoirTargetEnvKind env;
    ChoirTargetObjKind obj;
} ChoirTriple;


CHAPI_ATTR uint32_t    CHAPI_CALL  choirTargetArch_GetPointerBitWidth (ChoirTargetArchKind arch);
CHAPI_ATTR ChoirString CHAPI_CALL  choirTargetArch_GetName            (ChoirTargetArchKind arch);
CHAPI_ATTR ChoirString CHAPI_CALL  choirTargetSubArch_GetName         (ChoirTargetSubArchKind subarch);
CHAPI_ATTR ChoirString CHAPI_CALL  choirTargetVendor_GetName          (ChoirTargetVendorKind vendor);
CHAPI_ATTR ChoirString CHAPI_CALL  choirTargetOS_GetName              (ChoirTargetOSKind os);
CHAPI_ATTR ChoirString CHAPI_CALL  choirTargetEnv_GetName             (ChoirTargetEnvKind env);
CHAPI_ATTR ChoirString CHAPI_CALL  choirTargetObj_GetName             (ChoirTargetObjKind obj);

CHAPI_ATTR ChoirResult CHAPI_CALL  choirTriple_DefaultForHost         (ChoirTriple* out_triple);
CHAPI_ATTR ChoirResult CHAPI_CALL  choirTriple_Parse                  (const char* data, ChoirTriple* out_triple);
CHAPI_ATTR ChoirBool   CHAPI_CALL  choirTriple_Equals                 (const ChoirTriple* a, const ChoirTriple* b);
CHAPI_ATTR size_t      CHAPI_CALL  choirTriple_FormatNormalForm       (ChoirDString* dstring, const ChoirTriple* triple);
CHAPI_ATTR ChoirString CHAPI_CALL  choirTriple_GetComponent           (const ChoirTriple* triple, int n);


#endif /* CHOIR__TARGET_H_ */
