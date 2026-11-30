#ifndef CINDER__CORE__INTERNAL_H_
#define CINDER__CORE__INTERNAL_H_


#include <choir/Core.h>
#include <choir/Support.h>

#include <cinder/API.h>
#include <cinder/AST.h>
#include <cinder/Core.h>

#include "../AST/Internal.h"


struct CinderTranslationUnit {
    const ChoirAllocator* allocator;

    ChoirDiagnostics* diags;

    ChoirStrings interned_idents;
    ChoirArena* ident_arena;

    ChoirStrings interned_strings;
    ChoirArena* string_arena;

    ChoirArena* token_arena;
};


#endif /* CINDER__CORE__INTERNAL_H_ */
