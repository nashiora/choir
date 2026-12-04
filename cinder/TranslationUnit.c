#include "Cinder.h"


CinderTranslationUnit*
cinderTranslationUnit_Create (const CinderAllocator* allocator)
{
    if (allocator == nullptr) {
        allocator = cinderLibCAllocator();
    }

    CinderTranslationUnit* unit = cinderAlloc(allocator, sizeof(*unit));
    cinderAssert(unit != nullptr);

    *unit = (CinderTranslationUnit) {
        .allocator = allocator,
        .diags = cinderDiagnostics_Create(allocator),
        .ident_arena = cinderArena_Create(allocator, 16 * 1024),
        .string_arena = cinderArena_Create(allocator, 32 * 1024),
        .token_arena = cinderArena_Create(allocator, 8 * sizeof(CinderToken) * 1024),
    };

    return unit;
}


void
cinderTranslationUnit_Destroy (CinderTranslationUnit* unit)
{
    if (unit == nullptr) return;

    const CinderAllocator* alloc = unit->allocator;
    cinderAssert(alloc != nullptr);

    cinderDa_Dealloc(&unit->interned_idents);
    cinderDa_Dealloc(&unit->interned_strings);

    cinderArena_Destroy(unit->ident_arena);
    cinderArena_Destroy(unit->string_arena);
    cinderArena_Destroy(unit->token_arena);

    cinderDealloc(alloc, unit);
}


CinderDiagnostics*
cinderTranslationUnit_GetDiagnostics (CinderTranslationUnit* unit)
{
    if (unit == nullptr) return nullptr;
    return unit->diags;
}
