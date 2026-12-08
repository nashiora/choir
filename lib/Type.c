#include <stdcountof.h>

#include <choir/Type.h>

#include "Internal.h"

static ChoirTypeRef
_choirType_Create (ChoirContextRef context, ChoirTypeKind kind)
{
    choirAssert(context != nullptr);
    choirAssert(kind != CHOIR_TYPE_INVALID);
    ChoirTypeRef type = choirArena_Alloc(context->handle_arena, sizeof(*type));
    choirAssert(type != nullptr);
    type->kind = kind;
    return type;
}

CHOIR_API ChoirTypeKind
choirType_GetKind (ChoirTypeRef type)
{
    if (type == nullptr) return CHOIR_TYPE_INVALID;
    return type->kind;
}

CHOIR_API ChoirBool
choirType_Equals (ChoirTypeRef a, ChoirTypeRef b)
{
    if (a == b) return CHOIR_TRUE;
    if (a == nullptr) return b == nullptr;
    if (b == nullptr) return CHOIR_FALSE;
    if (a->kind != b->kind) return CHOIR_FALSE;
    switch (a->kind) {
        default: return CHOIR_TRUE;
        case CHOIR_TYPE_INTEGER: return a->integer_bit_width == b->integer_bit_width;
        case CHOIR_TYPE_FUNCTION: {
            size_t return_count = a->function.return_count;
            if (return_count != b->function.return_count) return CHOIR_FALSE;
            size_t parameter_count = a->function.parameter_count;
            if (parameter_count != b->function.parameter_count) return CHOIR_FALSE;
            for (size_t i = 0; i < return_count; i++) {
                if (!choirType_Equals(a->function.return_types[i], b->function.return_types[i])) {
                    return CHOIR_FALSE;
                }
            }
            for (size_t i = 0; i < parameter_count; i++) {
                if (!choirType_Equals(a->function.parameter_types[i], b->function.parameter_types[i])) {
                    return CHOIR_FALSE;
                }
            }
            return CHOIR_TRUE;
        }
        case CHOIR_TYPE_STRUCT: {
            size_t field_count = a->structure.field_count;
            if (field_count != b->structure.field_count) return CHOIR_FALSE;
            for (size_t i = 0; i < field_count; i++) {
                if (!choirType_Equals(a->structure.field_types[i], b->structure.field_types[i])) {
                    return CHOIR_FALSE;
                }
            }
            return CHOIR_TRUE;
        }
        case CHOIR_TYPE_ARRAY: {
            if (a->array.element_count != b->array.element_count) return CHOIR_FALSE;
            return choirType_Equals(a->array.element_type, b->array.element_type);
        }
    }
}

CHOIR_API ChoirTypeRef
choirTypeVoid (ChoirContextRef context)
{
    if (context == nullptr) return nullptr;
    ChoirTypeRef* type_ptr = &context->type_void;
    if (*type_ptr == nullptr) {
        *type_ptr = _choirType_Create(context, CHOIR_TYPE_VOID);
    }
    return *type_ptr;
}

CHOIR_API ChoirTypeRef
choirTypePointer (ChoirContextRef context)
{
    if (context == nullptr) return nullptr;
    ChoirTypeRef* type_ptr = &context->type_pointer;
    if (*type_ptr == nullptr) {
        *type_ptr = _choirType_Create(context, CHOIR_TYPE_POINTER);
    }
    return *type_ptr;
}

CHOIR_API ChoirTypeRef
choirTypeInteger (ChoirContextRef context, uint16_t bit_width)
{
    if (context == nullptr) return nullptr;
    size_t index = bit_width / 8;
    if (index * 8 == bit_width && index < countof(context->type_integers)) {
        ChoirTypeRef* type_ptr = &context->type_integers[index];
        if (*type_ptr == nullptr) {
            ChoirTypeRef type = *type_ptr = _choirType_Create(context, CHOIR_TYPE_INTEGER);
            type->integer_bit_width = bit_width;
        }
        return *type_ptr;
    } else {
        ChoirTypeRef type = _choirType_Create(context, CHOIR_TYPE_INTEGER);
        type->integer_bit_width = bit_width;
        return type;
    }
}

CHOIR_API ChoirTypeRef
choirTypeSingle (ChoirContextRef context)
{
    if (context == nullptr) return nullptr;
    ChoirTypeRef* type_ptr = &context->type_single;
    if (*type_ptr == nullptr) {
        *type_ptr = _choirType_Create(context, CHOIR_TYPE_SINGLE);
    }
    return *type_ptr;
}

CHOIR_API ChoirTypeRef
choirTypeDouble (ChoirContextRef context)
{
    if (context == nullptr) return nullptr;
    ChoirTypeRef* type_ptr = &context->type_double;
    if (*type_ptr == nullptr) {
        *type_ptr = _choirType_Create(context, CHOIR_TYPE_DOUBLE);
    }
    return *type_ptr;
}

CHOIR_API ChoirTypeRef
choirTypeFunction (ChoirContextRef context, ChoirTypeRef* return_types, size_t return_count, ChoirTypeRef* parameter_types, size_t parameter_count)
{
    if (context == nullptr) return nullptr;
    ChoirTypeRef type = _choirType_Create(context, CHOIR_TYPE_FUNCTION);
    type->function.return_types = _choirContext_CopyArray(context, return_types, return_count, sizeof(*return_types));
    type->function.return_count = return_count;
    type->function.parameter_types = _choirContext_CopyArray(context, parameter_types, parameter_count, sizeof(*parameter_types));
    type->function.parameter_count = parameter_count;
    return type;
}

CHOIR_API ChoirTypeRef
choirTypeStruct (ChoirContextRef context, ChoirTypeRef* field_types, size_t field_count)
{
    if (context == nullptr) return nullptr;
    ChoirTypeRef type = _choirType_Create(context, CHOIR_TYPE_STRUCT);
    type->structure.field_types = _choirContext_CopyArray(context, field_types, field_count, sizeof(*field_types));
    type->structure.field_count = field_count;
    return type;
}

CHOIR_API ChoirTypeRef
choirTypeArray (ChoirContextRef context, ChoirTypeRef element_type, size_t element_count)
{
    if (context == nullptr) return nullptr;
    ChoirTypeRef type = _choirType_Create(context, CHOIR_TYPE_ARRAY);
    type->array.element_type = element_type;
    type->array.element_count = element_count;
    return type;
}
