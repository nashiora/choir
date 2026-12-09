#include <choir/Constant.h>

#include "Internal.h"

static ChoirConstantRef
_choirConstant_Create (ChoirContextRef context, ChoirConstantKind kind, ChoirTypeRef type)
{
    choirAssert(context != nullptr);
    choirAssert(kind != CHOIR_CONSTANT_INVALID);
    ChoirConstantRef constant = choirArena_Alloc(context->handle_arena, sizeof(*constant));
    choirAssert(constant != nullptr);
    constant->kind = kind;
    constant->type = type;
    return constant;
}

CHOIR_API ChoirValueRef
choirConstantInteger (ChoirContextRef context, ChoirTypeRef type, uint64_t value)
{
    if (context == nullptr || type == nullptr) return nullptr;
    if (type->kind != CHOIR_TYPE_INTEGER) return nullptr;
    ChoirConstantRef constant = _choirConstant_Create(context, CHOIR_CONSTANT_INTEGER, type);
    constant->integer = value;
    ChoirValueRef value_constant = _choirValue_Create(context, CHOIR_VALUE_CONSTANT);
    value_constant->constant = constant;
    return value_constant;
}

CHOIR_API ChoirValueRef
choirConstantFloating (ChoirContextRef context, ChoirTypeRef type, double value)
{
    if (context == nullptr || type == nullptr) return nullptr;
    if (type->kind != CHOIR_TYPE_SINGLE && type->kind != CHOIR_TYPE_DOUBLE) return nullptr;
    ChoirConstantRef constant = _choirConstant_Create(context, CHOIR_CONSTANT_FLOATING, type);
    constant->floating = value;
    ChoirValueRef value_constant = _choirValue_Create(context, CHOIR_VALUE_CONSTANT);
    value_constant->constant = constant;
    return value_constant;
}

CHOIR_API ChoirValueRef
choirConstantBuffer (ChoirContextRef context, ChoirMemoryBufferRef value)
{
    if (context == nullptr) return nullptr;
    ChoirTypeRef type = choirTypePointer(context);
    ChoirConstantRef constant = _choirConstant_Create(context, CHOIR_CONSTANT_BUFFER, type);
    constant->buffer = value;
    ChoirValueRef value_constant = _choirValue_Create(context, CHOIR_VALUE_CONSTANT);
    value_constant->constant = constant;
    return value_constant;
}

CHOIR_API ChoirValueRef
choirConstantArray (ChoirContextRef context, ChoirTypeRef type, const ChoirValueRef* elements)
{
    if (context == nullptr || type == nullptr) return nullptr;
    if (type->kind != CHOIR_TYPE_ARRAY) return nullptr;
    ChoirTypeRef element_type = type->array.element_type;
    size_t element_count = type->array.element_count;
    for (size_t i = 0; i < element_count; i++) {
        ChoirTypeRef element_type2 = choirValue_GetType(elements[i]);
        if (!choirType_Equals(element_type, element_type2)) {
            return nullptr;
        }
    }
    ChoirConstantRef constant = _choirConstant_Create(context, CHOIR_CONSTANT_ARRAY, type);
    constant->array.element_values = _choirContext_CopyArray(context, elements, element_count, sizeof(*elements));
    constant->array.element_count = element_count;
    ChoirValueRef value_constant = _choirValue_Create(context, CHOIR_VALUE_CONSTANT);
    value_constant->constant = constant;
    return value_constant;
}

CHOIR_API ChoirConstantKind
choirConstant_GetKind (ChoirConstantRef constant)
{
    if (constant == nullptr) return CHOIR_CONSTANT_INVALID;
    return constant->kind;
}

CHOIR_API ChoirTypeRef
choirConstant_GetType (ChoirConstantRef constant)
{
    if (constant == nullptr) return nullptr;
    return constant->type;
}

CHOIR_API uint64_t
choirConstant_GetIntegerValue (ChoirConstantRef constant)
{
    if (constant == nullptr || constant->kind != CHOIR_CONSTANT_INTEGER) return 0;
    return constant->integer;
}

CHOIR_API double
choirConstant_GetFloatingValue (ChoirConstantRef constant)
{
    if (constant == nullptr || constant->kind != CHOIR_CONSTANT_FLOATING) return 0.0;
    return constant->floating;
}

CHOIR_API ChoirMemoryBufferRef
choirConstant_GetBuffer (ChoirConstantRef constant)
{
    if (constant == nullptr || constant->kind != CHOIR_CONSTANT_INTEGER) return nullptr;
    return constant->buffer;
}

CHOIR_API const ChoirValueRef*
choirConstant_GetArrayElements (ChoirConstantRef constant)
{
    if (constant == nullptr || constant->kind != CHOIR_CONSTANT_ARRAY) return nullptr;
    return constant->array.element_values;
}

CHOIR_API ChoirValueRef
choirConstant_GetArrayElementAt (ChoirConstantRef constant, size_t element_index)
{
    if (constant == nullptr || constant->kind != CHOIR_CONSTANT_ARRAY) return nullptr;
    if (element_index >= constant->array.element_count) return nullptr;
    return constant->array.element_values[element_index];
}

CHOIR_API size_t
choirConstant_GetArrayElementCount (ChoirConstantRef constant)
{
    if (constant == nullptr || constant->kind != CHOIR_CONSTANT_ARRAY) return 0;
    return constant->array.element_count;
}

