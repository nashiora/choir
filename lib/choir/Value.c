#include <choir/Value.h>

#include "Internal.h"

ChoirValueRef
_choirValue_Create (ChoirContextRef context, ChoirValueKind kind)
{
    choirAssert(context != nullptr);
    choirAssert(kind != CHOIR_VALUE_INVALID);
    ChoirValueRef value = choirArena_Alloc(context->handle_arena, sizeof(*value));
    choirAssert(value != nullptr);
    value->kind = kind;
    return value;
}

CHOIR_API ChoirValueKind
choirValue_GetKind (ChoirValueRef value)
{
    if (value == nullptr) return CHOIR_VALUE_INVALID;
    return value->kind;
}

CHOIR_API ChoirTypeRef
choirValue_GetType (ChoirValueRef value)
{
    if (value == nullptr) return nullptr;
    switch (value->kind) {
        case CHOIR_VALUE_INVALID: return nullptr;
        case CHOIR_VALUE_CONSTANT: return value->constant->type;
        case CHOIR_VALUE_GLOBAL: return value->global->type;
        case CHOIR_VALUE_FUNCTION: return value->function->type;
        case CHOIR_VALUE_FUNCTION_PARAM: return choirValue_GetFunctionParamType(value);
        case CHOIR_VALUE_BLOCK: return nullptr; // TODO(local): should we have a block type for some instructions to know about?
        case CHOIR_VALUE_BLOCK_PARAM: return choirValue_GetBlockParamType(value);
        case CHOIR_VALUE_RESULT: return choirValue_GetResultType(value);
    }
}

CHOIR_API ChoirString
choirValue_GetName (ChoirValueRef value)
{
    if (value == nullptr) return CHOIR_STR_EMPTY;
    switch (value->kind) {
        case CHOIR_VALUE_INVALID: return CHOIR_STR_CONST("<invalid>");
        case CHOIR_VALUE_CONSTANT: return CHOIR_STR_CONST("<constant>");
        case CHOIR_VALUE_GLOBAL: return value->global->name;
        case CHOIR_VALUE_FUNCTION: return value->function->name;
        case CHOIR_VALUE_FUNCTION_PARAM: return choirValue_GetFunctionParamName(value);
        case CHOIR_VALUE_BLOCK: return value->block->name; // TODO(local): should we have a block type for some instructions to know about?
        case CHOIR_VALUE_BLOCK_PARAM: return choirValue_GetBlockParamName(value);
        case CHOIR_VALUE_RESULT: return choirValue_GetResultName(value);
    }
}


CHOIR_API ChoirValueRef
choirValue_FromGlobal (ChoirGlobalRef global)
{
    if (global == nullptr) return nullptr;
    choirAssert(global->value != nullptr);
    return global->value;
}

CHOIR_API ChoirValueRef
choirValue_FromFunction (ChoirFunctionRef function)
{
    if (function == nullptr) return nullptr;
    choirAssert(function->value != nullptr);
    return function->value;
}

CHOIR_API ChoirValueRef
choirValue_FromFunctionParameter (ChoirFunctionRef function, size_t parameter_index)
{
    if (function == nullptr) return nullptr;
    if (parameter_index >= function->parameter_count) return nullptr;
    choirAssert(function->parameter_values != nullptr);
    return function->parameter_values[parameter_index];
}

CHOIR_API ChoirValueRef
choirValue_FromBlock (ChoirBlockRef block)
{
    if (block == nullptr) return nullptr;
    choirAssert(block->value != nullptr);
    return block->value;
}

CHOIR_API ChoirValueRef
choirValue_FromBlockParameter (ChoirBlockRef block, size_t parameter_index)
{
    if (block == nullptr) return nullptr;
    if (parameter_index >= block->parameter_count) return nullptr;
    choirAssert(block->parameter_values != nullptr);
    return block->parameter_values[parameter_index];
}

CHOIR_API ChoirValueRef
choirValue_FromResult (ChoirInstructionRef instruction, size_t result_index)
{
    if (instruction == nullptr) return nullptr;
    if (result_index >= instruction->result_count) return nullptr;
    choirAssert(instruction->result_values != nullptr);
    return instruction->result_values[result_index];
}

CHOIR_API ChoirGlobalRef
choirValue_GetGlobal (ChoirValueRef value)
{
    if (value == nullptr || value->kind != CHOIR_VALUE_GLOBAL) return nullptr;
    return value->global;
}

CHOIR_API ChoirFunctionRef
choirValue_GetFunction (ChoirValueRef value)
{
    if (value == nullptr || value->kind != CHOIR_VALUE_FUNCTION) return nullptr;
    return value->function;
}

CHOIR_API ChoirTypeRef
choirValue_GetFunctionParamType (ChoirValueRef value)
{
    if (value == nullptr || value->kind != CHOIR_VALUE_FUNCTION_PARAM) return nullptr;
    ChoirFunctionRef function = value->function_parameter.function;
    choirAssert(function != nullptr);
    ChoirTypeRef function_type = function->type;
    choirAssert(function_type != nullptr);
    choirAssert(function_type->kind == CHOIR_TYPE_FUNCTION);
    size_t parameter_index = value->function_parameter.parameter_index;
    if (parameter_index >= function_type->function.parameter_count) return nullptr;
    choirAssert(function_type->function.parameter_types != nullptr);
    return function_type->function.parameter_types[parameter_index];
}

CHOIR_API ChoirString
choirValue_GetFunctionParamName (ChoirValueRef value)
{
    if (value == nullptr || value->kind != CHOIR_VALUE_FUNCTION_PARAM) return CHOIR_STR_EMPTY;
    return value->function_parameter.function->parameter_names[value->function_parameter.parameter_index];
}

CHOIR_API size_t
choirValue_GetFunctionParamIndex (ChoirValueRef value)
{
    if (value == nullptr || value->kind != CHOIR_VALUE_FUNCTION_PARAM) return 0;
    return value->function_parameter.parameter_index;
}

CHOIR_API ChoirBlockRef
choirValue_GetBlock (ChoirValueRef value)
{
    if (value == nullptr || value->kind != CHOIR_VALUE_BLOCK) return nullptr;
    return value->block;
}

CHOIR_API ChoirTypeRef
choirValue_GetBlockParamType (ChoirValueRef value)
{
    if (value == nullptr || value->kind != CHOIR_VALUE_BLOCK_PARAM) return nullptr;
    ChoirBlockRef block = value->block_parameter.block;
    choirAssert(block != nullptr);
    size_t parameter_index = value->block_parameter.parameter_index;
    if (parameter_index >= block->parameter_count) return nullptr;
    choirAssert(block->parameter_types != nullptr);
    return block->parameter_types[parameter_index];
}

CHOIR_API ChoirString
choirValue_GetBlockParamName (ChoirValueRef value)
{
    if (value == nullptr || value->kind != CHOIR_VALUE_BLOCK_PARAM) return CHOIR_STR_EMPTY;
    return value->block_parameter.block->parameter_names[value->block_parameter.parameter_index];
}

CHOIR_API size_t
choirValue_GetBlockParamIndex (ChoirValueRef value)
{
    if (value == nullptr || value->kind != CHOIR_VALUE_BLOCK_PARAM) return 0;
    return value->block_parameter.parameter_index;
}

CHOIR_API ChoirInstructionRef
choirValue_GetResultInstruction (ChoirValueRef value)
{
    if (value == nullptr || value->kind != CHOIR_VALUE_RESULT) return 0;
    return value->result.instruction;
}

CHOIR_API ChoirTypeRef
choirValue_GetResultType (ChoirValueRef value)
{
    if (value == nullptr || value->kind != CHOIR_VALUE_RESULT) return 0;
    ChoirInstructionRef instruction = value->result.instruction;
    choirAssert(instruction != nullptr);
    size_t result_index = value->result.result_index;
    if (result_index >= instruction->result_count) return nullptr;
    choirAssert(instruction->result_types != nullptr);
    return instruction->result_types[result_index];
}

CHOIR_API ChoirString
choirValue_GetResultName (ChoirValueRef value)
{
    if (value == nullptr || value->kind != CHOIR_VALUE_RESULT) return CHOIR_STR_EMPTY;
    return value->result.instruction->result_names[value->result.result_index];
}

CHOIR_API size_t
choirValue_GetResultIndex (ChoirValueRef value)
{
    if (value == nullptr || value->kind != CHOIR_VALUE_RESULT) return 0;
    return value->result.result_index;
}
