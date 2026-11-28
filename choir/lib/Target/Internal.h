#ifndef CHOIR__TARGET__INTERNAL_H_
#define CHOIR__TARGET__INTERNAL_H_


#include <stdcountof.h>

#include <choir/API.h>
#include <choir/Support.h>
#include <choir/Target.h>

#include "../Support/DynamicArray.h"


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


struct ChoirTarget {
};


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


#endif /* CHOIR__TARGET__INTERNAL_H_ */
