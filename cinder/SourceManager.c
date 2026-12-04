#include <stddef.h>
#include <stdlib.h>

#include "Cinder.h"


CinderSourceManager*
cinderSourceManager_Create (const CinderAllocator* allocator)
{
    if (allocator == nullptr) {
        allocator = cinderLibCAllocator();
    }

    CinderSourceManager* manager = cinderAlloc(allocator, sizeof(*manager));
    cinderAssert(manager != nullptr);

    CinderArena* source_arena = cinderArena_Create(allocator, 256 * sizeof(CinderSource));
    cinderAssert(source_arena != nullptr);

    CinderArena* text_arena = cinderArena_Create(allocator, 0);
    cinderAssert(text_arena != nullptr);

    *manager = (CinderSourceManager) {
        .allocator = allocator,
        .sources.allocator = allocator,
        .source_arena = source_arena,
        .text_arena = text_arena,
    };

    return manager;
}


void
cinderSourceManager_Destroy (CinderSourceManager* manager)
{
    if (manager == nullptr) return;

    const CinderAllocator* alloc = manager->allocator;
    cinderAssert(alloc != nullptr);

    cinderArena_Destroy(manager->source_arena);
    cinderArena_Destroy(manager->text_arena);

    // *manager = (CinderSourceManager) {0};
    cinderDealloc(alloc, manager);
}


CinderSource*
cinderSourceManager_GetSource (CinderSourceManager* manager, const char* name, const char* text)
{
    if (manager == nullptr || name == nullptr || text == nullptr) return nullptr;
    return nullptr;
}


CinderSource*
cinderSourceManager_GetSourceFromFile (CinderSourceManager* manager, const char* file_path)
{
    if (manager == nullptr || file_path == nullptr) return nullptr;
    bool result = true;

    CinderString source_text;
    result = _cinderReadFileText(&source_text, file_path);
    if (!result) return nullptr;

    CinderSource* source = malloc(sizeof(*source));
    cinderAssert(source != nullptr);

    *source = (CinderSource) {
        .name = cinderString(file_path),
        .text = source_text,
    };

    cinderDa_Push(&manager->sources, source);
    return source;
}
