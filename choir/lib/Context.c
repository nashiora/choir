#include <choir/Core.h>
#include <choir/Support.h>

#include "Internal.h"


CHAPI_ATTR ChoirResult CHAPI_CALL
choirContext_Create  (const ChoirAllocator* allocator, ChoirContext** out_context)
{
    if (out_context == nullptr) return CHOIR_NULL_OUT_PARAMETER;

    if (allocator == nullptr) {
        allocator = choirLibCAllocator();
    }

    ChoirContext* context = choirAlloc(allocator, sizeof(*context));
    choirAssert(context != nullptr);

    ChoirArena* string_arena = choirArena_Create(allocator, 64 * 1024);
    choirAssert(string_arena != nullptr);

    ChoirArena* handle_arena = choirArena_Create(allocator, 64 * 1024);
    choirAssert(handle_arena != nullptr);

    *context = (ChoirContext) {
        .allocator = allocator,
        .modules.allocator = allocator,
        .string_arena = string_arena,
        .handle_arena = handle_arena,
    };

    *out_context = context;
    return CHOIR_OK;
}


CHAPI_ATTR void CHAPI_CALL
choirContext_Destroy (ChoirContext* context)
{
    if (context == nullptr) return;

    const ChoirAllocator* alloc = context->allocator;
    choirAssert(alloc != nullptr);

    for (size_t i = 0; i < context->modules.count; i++) {
        ChoirModule* module = context->modules.data[i];
        _choirModule_Deinit(module);
    }

    choirArena_Destroy(context->string_arena);
    choirArena_Destroy(context->handle_arena);

    // *context = (ChoirContext) {0};
    choirDealloc(alloc, context);
}
