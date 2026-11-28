// TODO(local): remove libc assert.h
#include <assert.h>
#include <stdcountof.h>
#include <stddefer.h>
#include <string.h>

#include <choir/Target.h>

#include "Internal.h"


CHAPI_ATTR uint32_t CHAPI_CALL
choirTargetArch_GetPointerBitWidth (ChoirTargetArchKind arch)
{
    return _choirArchPointerSizeInBits[arch];
}


CHAPI_ATTR ChoirString CHAPI_CALL
choirTargetArch_GetName (ChoirTargetArchKind arch)
{
    return _choirArchStrings[arch];
}


CHAPI_ATTR ChoirString CHAPI_CALL
choirTargetSubArch_GetName (ChoirTargetSubArchKind subarch)
{
    return _choirSubArchStrings[subarch];
}


CHAPI_ATTR ChoirString CHAPI_CALL
choirTargetVendor_GetName (ChoirTargetVendorKind vendor)
{
    return _choirVendorStrings[vendor];
}


CHAPI_ATTR ChoirString CHAPI_CALL
choirTargetOS_GetName (ChoirTargetOSKind os)
{
    return _choirOSStrings[os];
}


CHAPI_ATTR ChoirString CHAPI_CALL
choirTargetEnv_GetName (ChoirTargetEnvKind env)
{
    return _choirEnvStrings[env];
}


CHAPI_ATTR ChoirString CHAPI_CALL
choirTargetObj_GetName (ChoirTargetObjKind obj)
{
    return _choirObjStrings[obj];
}


CHAPI_ATTR ChoirResult CHAPI_CALL
choirTriple_DefaultForHost (ChoirTriple* out_triple)
{
    if (out_triple == nullptr) return CHOIR_NULL_OUT_PARAMETER;
    return CHOIR_ERROR;
}


CHAPI_ATTR ChoirResult CHAPI_CALL
choirTriple_Parse (const char* data_cstring, ChoirTriple* out_triple)
{
    if (out_triple == nullptr) return CHOIR_NULL_OUT_PARAMETER;
    if (data_cstring == nullptr) return CHOIR_INVALID_PARAMETER;

    ChoirStrings pieces = {0};
    defer choirDa_Dealloc(&pieces);
    _choirDynamicArray_EnsureCapcity(&pieces.allocator, (void**) &pieces.data, &pieces.capacity, sizeof(*pieces.data), countof(out_triple->normal_pieces));

    ChoirString data = choirString(data_cstring);
    pieces.count = choirString_SplitInto(data, '-', pieces.data, pieces.capacity);

    ChoirTargetArchKind arch = CHOIR_TARGET_ARCH_UNKNOWN;
    ChoirTargetSubArchKind subarch = CHOIR_TARGET_SUBARCH_NONE;
    ChoirTargetVendorKind vendor = CHOIR_TARGET_VENDOR_UNKNOWN;
    ChoirTargetOSKind os = CHOIR_TARGET_OS_UNKNOWN;
    ChoirTargetEnvKind environment = CHOIR_TARGET_ENV_UNKNOWN;
    ChoirTargetObjKind object_format = CHOIR_TARGET_OBJ_UNKNOWN;

    if (pieces.count > 0) arch = _choirTriple_ParseArch(pieces.data[0]);
    if (pieces.count > 1) vendor = _choirTriple_ParseVendor(pieces.data[1]);
    if (pieces.count > 2) os = _choirTriple_ParseOS(pieces.data[2]);
    if (pieces.count > 3) environment = _choirTriple_ParseEnvironment(pieces.data[3]);

    bool found[] = {
        arch != CHOIR_TARGET_ARCH_UNKNOWN,
        vendor != CHOIR_TARGET_VENDOR_UNKNOWN,
        os != CHOIR_TARGET_OS_UNKNOWN,
        environment != CHOIR_TARGET_ENV_UNKNOWN,
        // CHOIR_FALSE,
    };

    for (size_t pos = 0; pos < countof(found); pos++) {
        if (found[pos]) continue; /* already in canonical position */

        for (size_t i = 0; i < pieces.count; i++) {
            if (i < countof(found) && found[i]) continue; /* don't re-parse anything already matched */

            bool is_valid = CHOIR_FALSE;
            ChoirString piece = pieces.data[i];

            switch (pos) {
                case 0: {
                    arch = _choirTriple_ParseArch(piece);
                    is_valid = arch != CHOIR_TARGET_ARCH_UNKNOWN;
                } break;

                case 1: {
                    vendor = _choirTriple_ParseVendor(piece);
                    is_valid = vendor != CHOIR_TARGET_VENDOR_UNKNOWN;
                } break;

                case 2: {
                    os = _choirTriple_ParseOS(piece);
                    is_valid = os != CHOIR_TARGET_OS_UNKNOWN;
                } break;

                case 3: {
                    environment = _choirTriple_ParseEnvironment(piece);
                    is_valid = environment != CHOIR_TARGET_ENV_UNKNOWN;

                    if (!is_valid) {
                        object_format = _choirTriple_ParseObjectFormat(piece);
                        is_valid = object_format != CHOIR_TARGET_OBJ_UNKNOWN;
                    }
                } break;
            }

            if (!is_valid) continue; /* try the next component */

            if (pos < i) {
                ChoirString current_piece = pieces.data[i];
                pieces.data[i] = (ChoirString) {0};

                for (size_t j = pos; current_piece.count != 0 && j < pieces.count; j++) {
                    while (j < countof(found) && found[j]) {
                        j++;
                    }

                    ChoirString temp = current_piece;
                    current_piece = pieces.data[j];
                    pieces.data[j] = temp;
                }
            } else if (pos > i) {
                do {
                    ChoirString current_piece = {0};

                    for (size_t j = i; j < pieces.count; ) {
                        ChoirString temp = current_piece;
                        current_piece = pieces.data[j];
                        pieces.data[j] = temp;

                        if (current_piece.count == 0) break;
                        while (++j < countof(found) && found[j]) { /* do nothing */ }
                    }

                    if (current_piece.count != 0) {
                        choirDa_Push(&pieces, current_piece);
                    }

                    while (++i < countof(found) && found[i]) { /* do nothing */ }
                } while (i < pos);
            }

            assert(pos < pieces.count && choirString_Equals(pieces.data[pos], piece) && "piece moved wrong");
            found[pos] = CHOIR_TRUE;
            break;
        }
    }

    if (found[0] && !found[1] && !found[2] && found[3] && choirString_EqualsCString(pieces.data[1], "none") && pieces.data[2].count == 0) {
        ChoirString temp = pieces.data[1];
        pieces.data[1] = pieces.data[2];
        pieces.data[2] = temp;
    }

    for (size_t i = 0; i < pieces.count; i++) {
        if (pieces.data[i].count == 0) {
            pieces.data[i] = CHOIR_STR_CONST("unknown");
        }
    }

    // any additional special case logic would go here.
    // at this point Arch, Vendor and OS have correct values.

    if (os == CHOIR_TARGET_OS_WINDOWS) {
        pieces.data[2] = CHOIR_STR_CONST("windows");
        if (environment == CHOIR_TARGET_ENV_UNKNOWN) {
            if (object_format == CHOIR_TARGET_OBJ_UNKNOWN || object_format == CHOIR_TARGET_OBJ_COFF) {
                pieces.data[3] = CHOIR_STR_CONST("msvc");
            } else {
                pieces.data[3] = _choirObjStrings[object_format];
            }
        }
    }

    if (os == CHOIR_TARGET_OS_WINDOWS && environment != CHOIR_TARGET_ENV_UNKNOWN) {
        if (object_format != CHOIR_TARGET_OBJ_UNKNOWN && object_format != CHOIR_TARGET_OBJ_COFF) {
            pieces.data[4] = _choirObjStrings[object_format];
        }
    }

    // re-parse anything that needs it after all that movement
    if (pieces.count > 0 && !found[0]) arch = _choirTriple_ParseArch(pieces.data[0]);
    if (pieces.count > 1 && !found[1]) vendor = _choirTriple_ParseVendor(pieces.data[1]);
    if (pieces.count > 2 && !found[2]) os = _choirTriple_ParseOS(pieces.data[2]);
    if (pieces.count > 3 && !found[3]) environment = _choirTriple_ParseEnvironment(pieces.data[3]);
    if (pieces.count > 4 && object_format == CHOIR_TARGET_OBJ_UNKNOWN) object_format = _choirTriple_ParseObjectFormat(pieces.data[4]);

    for (size_t i = 0; i < pieces.count; i++) {
        if (pieces.data[i].count == 0) {
            pieces.data[i] = CHOIR_STR_CONST("unknown");
        }
    }

    *out_triple = (ChoirTriple) {
        .data = data,
        .arch = arch,
        .vendor = vendor,
        .os = os,
        .env = environment,
        .obj = object_format,
    };

    if (pieces.count > countof(out_triple->normal_pieces)) pieces.count = countof(out_triple->normal_pieces);
    memcpy(out_triple->normal_pieces, pieces.data, sizeof(*pieces.data) * pieces.count);

    return CHOIR_OK;
}


CHAPI_ATTR ChoirBool CHAPI_CALL
choirTriple_Equals (const ChoirTriple* a, const ChoirTriple* b)
{
    if (a == b) return CHOIR_TRUE;
    return CHOIR_FALSE;
}


CHAPI_ATTR size_t CHAPI_CALL
choirTriple_FormatNormalForm (ChoirDString* dstring, const ChoirTriple* triple)
{
    if (dstring == nullptr || triple == nullptr) return 0;

    size_t dstring_initial_count = dstring->count;
    for (size_t i = 0; i < countof(triple->normal_pieces); i++) {
        ChoirString piece = triple->normal_pieces[i];
        if (piece.count == 0) break;
        if (i > 0) choirDString_AppendChar(dstring, '-');
        choirDString_AppendString(dstring, piece);
    }

    return dstring->count - dstring_initial_count;
}


CHAPI_ATTR ChoirString CHAPI_CALL
choirTriple_GetComponent (const ChoirTriple* triple, int n)
{
    ChoirString data = triple->data;
    ChoirString result = {0};
    while (n-- >= 0) {
        result = choirString_TakeUntil(&data, '-');
    }
    return result;
}
