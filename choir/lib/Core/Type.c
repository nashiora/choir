// TODO(local): remove libc assert.h
#include <assert.h>

#include <choir/Core.h>

#include "Internal.h"


ChoirType* CHAPI_CALL
_choirType_Create (ChoirContext* context, ChoirTypeKind kind)
{
    assert(context != nullptr);

    ChoirType* type = choirArena_Alloc(context->handle_arena, sizeof(*type));
    *type = (ChoirType) {
        .kind = kind,
        .bit_width = UINT32_MAX,
    };

    return type;
}


void CHAPI_CALL
_choirType_Deinit (ChoirType* type)
{
    if (type == nullptr) return;
}


CHAPI_ATTR uint32_t CHAPI_CALL
choirType_GetSize (ChoirType* type)
{
    if (type == nullptr) return 0;
    uint32_t size_in_bits = choirType_GetSizeInBits(type);
    // NOTE(local): we can replace this with an alignment helper function if desired.
    return (size_in_bits + (8 - (size_in_bits % 8)) % 8) / 8;
}


CHAPI_ATTR uint32_t CHAPI_CALL
choirType_GetSizeInBits (ChoirType* type)
{
    if (type == nullptr) return 0;

    if (type->bit_width == UINT32_MAX) {
        switch (type->kind) {
            default: assert(false && "unhandled (or impossible) choir type kind in choirType_GetSizeInBits");
        }
    }

    return type->bit_width;
}


CHAPI_ATTR ChoirType* CHAPI_CALL
choirVoidType (ChoirContext* context)
{
    if (context == nullptr) return nullptr;

    if (context->type_void == nullptr) {
        ChoirType* type_void = _choirType_Create(context, CHOIR_TYPE_VOID);
        type_void->bit_width = 0;
        context->type_void = type_void;
    }

    return context->type_void;
}


CHAPI_ATTR ChoirType* CHAPI_CALL
choirPointerType (ChoirContext* context)
{
    if (context == nullptr) return nullptr;

    if (context->type_void == nullptr) {
        ChoirType* type_void = _choirType_Create(context, CHOIR_TYPE_POINTER);
        context->type_void = type_void;
    }

    return context->type_void;
}


CHAPI_ATTR ChoirType* CHAPI_CALL
choirIntType (ChoirContext* context, uint32_t bit_count)
{
    if (context == nullptr) return nullptr;

    ChoirType* type_uncached = nullptr;
    ChoirType** type_int_ptr = nullptr;

    switch (bit_count) {
        default: type_int_ptr = &type_uncached; break;
        case  8: type_int_ptr = &context->type_int_common[0]; break;
        case 16: type_int_ptr = &context->type_int_common[1]; break;
        case 32: type_int_ptr = &context->type_int_common[2]; break;
        case 64: type_int_ptr = &context->type_int_common[3]; break;
    }

    if (*type_int_ptr == nullptr) {
        ChoirType* type_int = _choirType_Create(context, CHOIR_TYPE_INTEGER);
        type_int->bit_width = bit_count;
        *type_int_ptr = type_int;
    }

    return *type_int_ptr;
}


CHAPI_ATTR ChoirType* CHAPI_CALL
choirInt8Type (ChoirContext* context)
{
    return choirIntType(context, 8);
}


CHAPI_ATTR ChoirType* CHAPI_CALL
choirInt16Type (ChoirContext* context)
{
    return choirIntType(context, 16);
}


CHAPI_ATTR ChoirType* CHAPI_CALL
choirInt32Type (ChoirContext* context)
{
    return choirIntType(context, 32);
}


CHAPI_ATTR ChoirType* CHAPI_CALL
choirInt64Type (ChoirContext* context)
{
    return choirIntType(context, 64);
}
