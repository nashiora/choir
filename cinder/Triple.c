#include <stdcountof.h>
#include <stddefer.h>
#include <string.h>

#include "Cinder.h"


static CinderString _cinderArchStrings[] = {
#define CINDER_TARGET_ARCH(Id, Name, PointerBits)  [CINDER_TARGET_ARCH_##Id] = CINDER_STR_CONST(Name),
#include "TargetInfoX.h"
};

static uint32_t _cinderArchPointerSizeInBits[] = {
#define CINDER_TARGET_ARCH(Id, Name, PointerBits)  [CINDER_TARGET_ARCH_##Id] = PointerBits,
#include "TargetInfoX.h"
};

static CinderString _cinderSubArchStrings[] = {
#define CINDER_TARGET_SUBARCH(Id, Name)  [CINDER_TARGET_SUBARCH_##Id] = CINDER_STR_CONST(Name),
#include "TargetInfoX.h"
};

static CinderString _cinderVendorStrings[] = {
#define CINDER_TARGET_VENDOR(Id, Name)  [CINDER_TARGET_VENDOR_##Id] = CINDER_STR_CONST(Name),
#include "TargetInfoX.h"
};

static CinderString _cinderOSStrings[] = {
#define CINDER_TARGET_OS(Id, Name)  [CINDER_TARGET_OS_##Id] = CINDER_STR_CONST(Name),
#include "TargetInfoX.h"
};

static CinderString _cinderEnvStrings[] = {
#define CINDER_TARGET_ENV(Id, Name)  [CINDER_TARGET_ENV_##Id] = CINDER_STR_CONST(Name),
#include "TargetInfoX.h"
};

static CinderString _cinderObjStrings[] = {
#define CINDER_TARGET_OBJ(Id, Name)  [CINDER_TARGET_OBJ_##Id] = CINDER_STR_CONST(Name),
#include "TargetInfoX.h"
};


static inline CinderTargetArchKind
_cinderTriple_ParseArch (CinderString arch)
{
    for (size_t i = 0; i < countof(_cinderArchStrings); i++) {
        CinderString check = _cinderArchStrings[i];
        if (cinderString_Equals(arch, check)) {
            return (CinderTargetArchKind) i;
        }
    }

    return CINDER_TARGET_ARCH_UNKNOWN;
}


static inline CinderTargetVendorKind
_cinderTriple_ParseVendor (CinderString vendor)
{
    for (size_t i = 0; i < countof(_cinderVendorStrings); i++) {
        CinderString check = _cinderVendorStrings[i];
        if (cinderString_Equals(vendor, check)) {
            return (CinderTargetVendorKind) i;
        }
    }

    return CINDER_TARGET_VENDOR_UNKNOWN;
}


static inline CinderTargetOSKind
_cinderTriple_ParseOS (CinderString os)
{
    for (size_t i = 0; i < countof(_cinderOSStrings); i++) {
        CinderString check = _cinderOSStrings[i];
        if (cinderString_Equals(os, check)) {
            return (CinderTargetOSKind) i;
        }
    }

    return CINDER_TARGET_OS_UNKNOWN;
}


static inline CinderTargetEnvKind
_cinderTriple_ParseEnvironment (CinderString env)
{
    for (size_t i = 0; i < countof(_cinderEnvStrings); i++) {
        CinderString check = _cinderEnvStrings[i];
        if (cinderString_Equals(env, check)) {
            return (CinderTargetEnvKind) i;
        }
    }

    return CINDER_TARGET_ENV_UNKNOWN;
}


static inline CinderTargetObjKind
_cinderTriple_ParseObjectFormat (CinderString obj)
{
    for (size_t i = 0; i < countof(_cinderObjStrings); i++) {
        CinderString check = _cinderObjStrings[i];
        if (cinderString_Equals(obj, check)) {
            return (CinderTargetObjKind) i;
        }
    }

    return CINDER_TARGET_OBJ_UNKNOWN;
}


uint32_t
cinderTargetArch_GetPointerBitWidth (CinderTargetArchKind arch)
{
    return _cinderArchPointerSizeInBits[arch];
}


CinderString
cinderTargetArch_GetName (CinderTargetArchKind arch)
{
    return _cinderArchStrings[arch];
}


CinderString
cinderTargetSubArch_GetName (CinderTargetSubArchKind subarch)
{
    return _cinderSubArchStrings[subarch];
}


CinderString
cinderTargetVendor_GetName (CinderTargetVendorKind vendor)
{
    return _cinderVendorStrings[vendor];
}


CinderString
cinderTargetOS_GetName (CinderTargetOSKind os)
{
    return _cinderOSStrings[os];
}


CinderString
cinderTargetEnv_GetName (CinderTargetEnvKind env)
{
    return _cinderEnvStrings[env];
}


CinderString
cinderTargetObj_GetName (CinderTargetObjKind obj)
{
    return _cinderObjStrings[obj];
}


bool
cinderTriple_DefaultForHost (CinderTriple* out_triple)
{
    if (out_triple == nullptr) return false;
    return true;
}


bool
cinderTriple_Parse (const char* data_cstring, CinderTriple* out_triple)
{
    if (out_triple == nullptr) return false;
    if (data_cstring == nullptr) return false;

    CinderStrings pieces = {0};
    defer cinderDa_Dealloc(&pieces);
    _cinderDynamicArray_EnsureCapcity(&pieces.allocator, (void**) &pieces.data, &pieces.capacity, sizeof(*pieces.data), countof(out_triple->normal_pieces));

    CinderString data = cinderString(data_cstring);
    pieces.count = cinderString_SplitInto(data, '-', pieces.data, pieces.capacity);

    CinderTargetArchKind arch = CINDER_TARGET_ARCH_UNKNOWN;
    CinderTargetSubArchKind subarch = CINDER_TARGET_SUBARCH_NONE;
    CinderTargetVendorKind vendor = CINDER_TARGET_VENDOR_UNKNOWN;
    CinderTargetOSKind os = CINDER_TARGET_OS_UNKNOWN;
    CinderTargetEnvKind environment = CINDER_TARGET_ENV_UNKNOWN;
    CinderTargetObjKind object_format = CINDER_TARGET_OBJ_UNKNOWN;

    if (pieces.count > 0) arch = _cinderTriple_ParseArch(pieces.data[0]);
    if (pieces.count > 1) vendor = _cinderTriple_ParseVendor(pieces.data[1]);
    if (pieces.count > 2) os = _cinderTriple_ParseOS(pieces.data[2]);
    if (pieces.count > 3) environment = _cinderTriple_ParseEnvironment(pieces.data[3]);

    bool found[] = {
        arch != CINDER_TARGET_ARCH_UNKNOWN,
        vendor != CINDER_TARGET_VENDOR_UNKNOWN,
        os != CINDER_TARGET_OS_UNKNOWN,
        environment != CINDER_TARGET_ENV_UNKNOWN,
        // false,
    };

    for (size_t pos = 0; pos < countof(found); pos++) {
        if (found[pos]) continue; /* already in canonical position */

        for (size_t i = 0; i < pieces.count; i++) {
            if (i < countof(found) && found[i]) continue; /* don't re-parse anything already matched */

            bool is_valid = false;
            CinderString piece = pieces.data[i];

            switch (pos) {
                case 0: {
                    arch = _cinderTriple_ParseArch(piece);
                    is_valid = arch != CINDER_TARGET_ARCH_UNKNOWN;
                } break;

                case 1: {
                    vendor = _cinderTriple_ParseVendor(piece);
                    is_valid = vendor != CINDER_TARGET_VENDOR_UNKNOWN;
                } break;

                case 2: {
                    os = _cinderTriple_ParseOS(piece);
                    is_valid = os != CINDER_TARGET_OS_UNKNOWN;
                } break;

                case 3: {
                    environment = _cinderTriple_ParseEnvironment(piece);
                    is_valid = environment != CINDER_TARGET_ENV_UNKNOWN;

                    if (!is_valid) {
                        object_format = _cinderTriple_ParseObjectFormat(piece);
                        is_valid = object_format != CINDER_TARGET_OBJ_UNKNOWN;
                    }
                } break;
            }

            if (!is_valid) continue; /* try the next component */

            if (pos < i) {
                CinderString current_piece = pieces.data[i];
                pieces.data[i] = (CinderString) {0};

                for (size_t j = pos; current_piece.count != 0 && j < pieces.count; j++) {
                    while (j < countof(found) && found[j]) {
                        j++;
                    }

                    CinderString temp = current_piece;
                    current_piece = pieces.data[j];
                    pieces.data[j] = temp;
                }
            } else if (pos > i) {
                do {
                    CinderString current_piece = {0};

                    for (size_t j = i; j < pieces.count; ) {
                        CinderString temp = current_piece;
                        current_piece = pieces.data[j];
                        pieces.data[j] = temp;

                        if (current_piece.count == 0) break;
                        while (++j < countof(found) && found[j]) { /* do nothing */ }
                    }

                    if (current_piece.count != 0) {
                        cinderDa_Push(&pieces, current_piece);
                    }

                    while (++i < countof(found) && found[i]) { /* do nothing */ }
                } while (i < pos);
            }

            cinderAssertM(pos < pieces.count && cinderString_Equals(pieces.data[pos], piece), "piece moved wrong");
            found[pos] = true;
            break;
        }
    }

    if (found[0] && !found[1] && !found[2] && found[3] && cinderString_EqualsCString(pieces.data[1], "none") && pieces.data[2].count == 0) {
        CinderString temp = pieces.data[1];
        pieces.data[1] = pieces.data[2];
        pieces.data[2] = temp;
    }

    for (size_t i = 0; i < pieces.count; i++) {
        if (pieces.data[i].count == 0) {
            pieces.data[i] = CINDER_STR_CONST("unknown");
        }
    }

    // any additional special case logic would go here.
    // at this point Arch, Vendor and OS have correct values.

    if (os == CINDER_TARGET_OS_WINDOWS) {
        pieces.data[2] = CINDER_STR_CONST("windows");
        if (environment == CINDER_TARGET_ENV_UNKNOWN) {
            if (object_format == CINDER_TARGET_OBJ_UNKNOWN || object_format == CINDER_TARGET_OBJ_COFF) {
                pieces.data[3] = CINDER_STR_CONST("msvc");
            } else {
                pieces.data[3] = _cinderObjStrings[object_format];
            }
        }
    }

    if (os == CINDER_TARGET_OS_WINDOWS && environment != CINDER_TARGET_ENV_UNKNOWN) {
        if (object_format != CINDER_TARGET_OBJ_UNKNOWN && object_format != CINDER_TARGET_OBJ_COFF) {
            pieces.data[4] = _cinderObjStrings[object_format];
        }
    }

    // re-parse anything that needs it after all that movement
    if (pieces.count > 0 && !found[0]) arch = _cinderTriple_ParseArch(pieces.data[0]);
    if (pieces.count > 1 && !found[1]) vendor = _cinderTriple_ParseVendor(pieces.data[1]);
    if (pieces.count > 2 && !found[2]) os = _cinderTriple_ParseOS(pieces.data[2]);
    if (pieces.count > 3 && !found[3]) environment = _cinderTriple_ParseEnvironment(pieces.data[3]);
    if (pieces.count > 4 && object_format == CINDER_TARGET_OBJ_UNKNOWN) object_format = _cinderTriple_ParseObjectFormat(pieces.data[4]);

    for (size_t i = 0; i < pieces.count; i++) {
        if (pieces.data[i].count == 0) {
            pieces.data[i] = CINDER_STR_CONST("unknown");
        }
    }

    *out_triple = (CinderTriple) {
        .data = data,
        .arch = arch,
        .vendor = vendor,
        .os = os,
        .env = environment,
        .obj = object_format,
    };

    if (pieces.count > countof(out_triple->normal_pieces)) pieces.count = countof(out_triple->normal_pieces);
    memcpy(out_triple->normal_pieces, pieces.data, sizeof(*pieces.data) * pieces.count);

    return true;
}


bool
cinderTriple_Equals (const CinderTriple* a, const CinderTriple* b)
{
    if (a == b) return true;
    return false;
}


size_t
cinderTriple_FormatNormalForm (CinderDString* dstring, const CinderTriple* triple)
{
    if (dstring == nullptr || triple == nullptr) return 0;

    size_t dstring_initial_count = dstring->count;
    for (size_t i = 0; i < countof(triple->normal_pieces); i++) {
        CinderString piece = triple->normal_pieces[i];
        if (piece.count == 0) break;
        if (i > 0) cinderDString_AppendChar(dstring, '-');
        cinderDString_AppendString(dstring, piece);
    }

    return dstring->count - dstring_initial_count;
}


CinderString
cinderTriple_GetComponent (const CinderTriple* triple, int n)
{
    CinderString data = triple->data;
    CinderString result = {0};
    while (n-- >= 0) {
        result = cinderString_TakeUntil(&data, '-');
    }
    return result;
}
