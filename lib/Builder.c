#include <choir/Builder.h>

#include "Internal.h"

static ChoirInstructionRef
_choirInstruction_Create0 (ChoirBuilderRef builder, ChoirInstructionKind kind)
{
    ChoirContextRef context = builder->context;
    ChoirInstructionRef inst = choirArena_Alloc(context->handle_arena, sizeof(*inst));
    inst->context = context;
    inst->kind = kind;
    return inst;
}

static ChoirInstructionRef
_choirInstruction_Create (ChoirBuilderRef builder, ChoirInstructionKind kind, ChoirTypeRef* result_types, size_t result_count)
{
    ChoirContextRef context = builder->context;
    ChoirFunctionRef function = builder->function;
    ChoirInstructionRef inst = _choirInstruction_Create0(builder, kind);
    inst->result_types = _choirContext_CopyArray(context, result_types, result_count, sizeof(*result_types));
    inst->result_count = result_count;
    if (result_count > 0) {
        ChoirString* names = choirArena_Alloc(context->generic_arena, sizeof(*names) * result_count);
        ChoirValueRef* values = choirArena_Alloc(context->generic_arena, sizeof(*values) * result_count);
        for (size_t i = 0; i < result_count; i++) {
            ChoirString result_name = _choirContext_GetNextTempName(context, function);
            names[i] = result_name;
            ChoirValueRef result_value = _choirValue_Create(context, CHOIR_VALUE_RESULT);
            result_value->result.instruction = inst;
            result_value->result.result_index = i;
            values[i] = result_value;
        }
        inst->result_names = names;
        inst->result_values = values;
    }
    return inst;
}

static ChoirInstructionRef
_choirInstruction_Insert (ChoirBuilderRef builder, ChoirInstructionRef inst)
{
    ChoirBlockRef block = builder->block;
    inst->block = block;
    if (builder->insert_after == nullptr) {
        if (block->head != nullptr) block->head->prev = inst;
        inst->next = block->head;
        block->head = inst;
    } else if (builder->insert_after == block->tail) {
        inst->prev = block->tail;
        block->tail->next = inst;
        block->tail = inst;
    } else {
        // somewhere in the middle
        ChoirInstructionRef prev = builder->insert_after->prev;
        ChoirInstructionRef next = builder->insert_after;
        inst->prev = prev;
        inst->next = next;
        prev->next = inst;
        next->prev = inst;
    }
    builder->insert_after = inst;
    return inst;
}

CHOIR_API ChoirBuilderRef
choirBuilder_Create (ChoirContextRef context)
{
    if (context == nullptr) return nullptr;
    choirAssert(context->handle_arena != nullptr);
    ChoirBuilderRef builder = choirAlloc(context->allocator, sizeof(*builder));
    builder->context = context;
    return builder;
}

CHOIR_API void
choirBuilder_Destroy (ChoirBuilderRef builder)
{
    if (builder == nullptr) return;
    choirAssert(builder->context != nullptr);
    ChoirAllocatorRef allocator = builder->context->allocator;
    *builder = (struct ChoirOpaqueBuilder) {};
    choirDealloc(allocator, builder);
}

CHOIR_API ChoirFunctionRef
choirBuilder_GetInsertFunction (ChoirBuilderRef builder)
{
    if (builder == nullptr) return nullptr;
    return builder->function;
}

CHOIR_API ChoirBlockRef
choirBuilder_GetInsertBlock (ChoirBuilderRef builder)
{
    if (builder == nullptr) return nullptr;
    return builder->block;
}

CHOIR_API ChoirInstructionRef
choirBuilder_GetInsertInstruction (ChoirBuilderRef builder)
{
    if (builder == nullptr) return nullptr;
    return builder->insert_after;
}

CHOIR_API void
choirBuilder_PositionAtStart (ChoirBuilderRef builder, ChoirBlockRef block)
{
    if (builder == nullptr || block == nullptr) return;
    builder->function = block->function;
    builder->block = block;
    builder->insert_after = nullptr;
}

CHOIR_API void
choirBuilder_PositionAtEnd (ChoirBuilderRef builder, ChoirBlockRef block)
{
    if (builder == nullptr || block == nullptr) return;
    choirAssert(block->function != nullptr);
    builder->function = block->function;
    builder->block = block;
    builder->insert_after = block->tail;
}

CHOIR_API void
choirBuilder_PositionBefore (ChoirBuilderRef builder, ChoirInstructionRef instruction)
{
    if (builder == nullptr || instruction == nullptr) return;
    ChoirBlockRef block = instruction->block;
    if (block == nullptr) return;
    choirAssert(block->function != nullptr);
    builder->function = block->function;
    builder->block = block;
    builder->insert_after = instruction->prev;
}

CHOIR_API void
choirBuilder_PositionAtAfter (ChoirBuilderRef builder, ChoirInstructionRef instruction)
{
    if (builder == nullptr || instruction == nullptr) return;
    ChoirBlockRef block = instruction->block;
    if (block == nullptr) return;
    choirAssert(block->function != nullptr);
    builder->function = block->function;
    builder->block = block;
    builder->insert_after = instruction;
}

CHOIR_API ChoirInstructionRef
choirBuildReturnVoid (ChoirBuilderRef builder)
{
    if (builder == nullptr) return nullptr;
    ChoirInstructionRef inst = _choirInstruction_Create0(builder, CHOIR_INST_RETURN_VOID);
    return _choirInstruction_Insert(builder, inst);
}

CHOIR_API ChoirInstructionRef
choirBuildReturn1 (ChoirBuilderRef builder, ChoirValueRef value)
{
    return choirBuildReturn(builder, &value, 1);
}

CHOIR_API ChoirInstructionRef
choirBuildReturn (ChoirBuilderRef builder, ChoirValueRef* values, size_t value_count)
{
    if (builder == nullptr) return nullptr;
    ChoirInstructionRef inst = _choirInstruction_Create0(builder, CHOIR_INST_RETURN);
    inst->_return.values = _choirContext_CopyArray(builder->context, values, value_count, sizeof(*values));
    inst->_return.count = value_count;
    return _choirInstruction_Insert(builder, inst);
}
