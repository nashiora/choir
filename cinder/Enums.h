#ifndef CINDER__ENUMS_H_
#define CINDER__ENUMS_H_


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

typedef enum CinderTokenKind {
#define CINDER_TOKEN(Id)  CINDER_TOKEN_##Id,
#include "TokenKindX.h"
} CinderTokenKind;


#endif /* CINDER__ENUMS_H_ */
