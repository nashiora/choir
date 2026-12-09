#include <choir/Function.h>

#include "Internal.h"

static ChoirBlockRef
_choirFunction_AppendBlock (ChoirFunctionRef function, ChoirBlockRef block)
{
    choirAssert(function != nullptr);
    choirAssert(block != nullptr);
    choirAssert(function == block->function);
    if (function->head == nullptr) {
        function->head = function->tail = block;
    } else {
        choirAssert(function->tail != nullptr);
        function->tail = function->tail->next = block;
    }
    return block;
}

CHOIR_API ChoirBlockRef
choirFunction_AppendBlock (ChoirFunctionRef function, const char* name)
{
    if (function == nullptr) return nullptr;
    ChoirContextRef context = function->context;
    choirAssert(context != nullptr);
    ChoirBlockRef block = choirArena_Alloc(context->handle_arena, sizeof(*block));
    ChoirValueRef value = _choirValue_Create(context, CHOIR_VALUE_BLOCK);
    value->block = block;
    block->context = context;
    block->function = function;
    block->value = value;
    block->name = _choirContext_InternString(context, name);
    return _choirFunction_AppendBlock(function, block);
}

CHOIR_API ChoirBlockRef
choirFunction_AppendBlockWithParameters (ChoirFunctionRef function, const char* name, ChoirTypeRef* parameter_types, size_t parameter_count)
{
    if (function == nullptr) return nullptr;
    ChoirBlockRef block = choirFunction_AppendBlock(function, name);
    choirAssert(block != nullptr);
    ChoirContextRef context = function->context;
    block->parameter_types = _choirContext_CopyArray(context, parameter_types, parameter_count, sizeof(*parameter_types));
    block->parameter_count = parameter_count;
    if (parameter_count > 0) {
        ChoirString* names = choirArena_Alloc(context->generic_arena, sizeof(*names) * parameter_count);
        ChoirValueRef* values = choirArena_Alloc(context->generic_arena, sizeof(*values) * parameter_count);
        for (size_t i = 0; i < parameter_count; i++) {
            ChoirString parameter_name = _choirContext_GetNextTempName(context, function);
            names[i] = parameter_name;
            ChoirValueRef parameter_value = _choirValue_Create(context, CHOIR_VALUE_BLOCK_PARAM);
            parameter_value->block_parameter.block = block;
            parameter_value->block_parameter.parameter_index = i;
            values[i] = parameter_value;
        }
        block->parameter_names = names;
        block->parameter_values = values;
    }
    return block;
}
