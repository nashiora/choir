#include "Cinder.h"


CinderTranslationUnit*
cinderTranslationUnit_Create (const ChoirAllocator* allocator)
{
    if (allocator == nullptr) {
        allocator = choirLibCAllocator();
    }

    CinderTranslationUnit* unit = choirAlloc(allocator, sizeof(*unit));
    choirAssert(unit != nullptr);

    *unit = (CinderTranslationUnit) {
        .allocator = allocator,
        .diags = choirDiagnostics_Create(allocator),
        .ident_arena = choirArena_Create(allocator, 16 * 1024),
        .string_arena = choirArena_Create(allocator, 32 * 1024),
        .token_arena = choirArena_Create(allocator, 8 * sizeof(CinderToken) * 1024),
    };

    return unit;
}


void
cinderTranslationUnit_Destroy (CinderTranslationUnit* unit)
{
    if (unit == nullptr) return;

    const ChoirAllocator* alloc = unit->allocator;
    choirAssert(alloc != nullptr);

    choirDa_Dealloc(&unit->interned_idents);
    choirDa_Dealloc(&unit->interned_strings);

    choirArena_Destroy(unit->ident_arena);
    choirArena_Destroy(unit->string_arena);
    choirArena_Destroy(unit->token_arena);

    choirDealloc(alloc, unit);
}


ChoirDiagnostics*
cinderTranslationUnit_GetDiagnostics (CinderTranslationUnit* unit)
{
    if (unit == nullptr) return nullptr;
    return unit->diags;
}
