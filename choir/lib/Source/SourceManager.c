// TODO(local): remove libc assert.h
#include <assert.h>
#include <stddef.h>
#include <stdlib.h>

#include <choir/API.h>
#include <choir/Source.h>
#include <choir/Support.h>

#include "Internal.h"


CHAPI_ATTR ChoirResult CHAPI_CALL
choirSourceManager_Create (const ChoirAllocator* allocator, ChoirSourceManager** out_manager)
{
    if (out_manager == nullptr) return CHOIR_NULL_OUT_PARAMETER;

    if (allocator == nullptr) {
        allocator = choirLibCAllocator();
    }

    ChoirSourceManager* manager = choirAlloc(allocator, sizeof(*manager));
    assert(manager != nullptr);

    ChoirArena* source_arena = choirArena_Create(allocator, 256 * sizeof(ChoirSource));
    assert(source_arena != nullptr);

    ChoirArena* text_arena = choirArena_Create(allocator, 0);
    assert(text_arena != nullptr);

    *manager = (ChoirSourceManager) {
        .allocator = allocator,
        .sources.allocator = allocator,
        .source_arena = source_arena,
        .text_arena = text_arena,
    };

    *out_manager = manager;
    return CHOIR_OK;
}


CHAPI_ATTR void CHAPI_CALL
choirSourceManager_Destroy (ChoirSourceManager* manager)
{
    if (manager == nullptr) return;

    const ChoirAllocator* alloc = manager->allocator;
    assert(alloc != nullptr);

    choirArena_Destroy(manager->source_arena);
    choirArena_Destroy(manager->text_arena);

    // *manager = (ChoirSourceManager) {0};
    choirDealloc(alloc, manager);
}


CHAPI_ATTR ChoirResult CHAPI_CALL
choirSourceManager_GetSource (ChoirSourceManager* manager, const char* name, const char* text, ChoirSource** out_source)
{
    if (out_source == nullptr) return CHOIR_NULL_OUT_PARAMETER;
    *out_source = nullptr;

    if (manager == nullptr || name == nullptr || text == nullptr) return CHOIR_INVALID_PARAMETER;

    return CHOIR_OK;
}


CHAPI_ATTR ChoirResult CHAPI_CALL
choirSourceManager_GetSourceFromFile (ChoirSourceManager* manager, const char* file_path, ChoirSource** out_source)
{
    if (out_source == nullptr) return CHOIR_NULL_OUT_PARAMETER;
    *out_source = nullptr;

    if (manager == nullptr || file_path == nullptr) return CHOIR_INVALID_PARAMETER;
    ChoirResult result = CHOIR_OK;

    ChoirString source_text;
    result = _choirReadFileText(&source_text, file_path);
    if (result != CHOIR_OK) return result;

    ChoirSource* source = malloc(sizeof(*source));
    assert(source != nullptr);

    *source = (ChoirSource) {
        .name = choirString(file_path),
        .text = source_text,
    };

    choirDa_Push(&manager->sources, source);
    *out_source = source;

    return CHOIR_OK;
}
