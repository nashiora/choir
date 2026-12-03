#ifndef CINDER__CORE__INTERNAL_H_
#define CINDER__CORE__INTERNAL_H_


#include <choir/Core.h>
#include <choir/Support.h>

#include <cinder/API.h>
#include <cinder/Core.h>


struct CinderTranslationUnit {
    const ChoirAllocator* allocator;

    ChoirDiagnostics* diags;

    ChoirStrings interned_idents;
    ChoirArena* ident_arena;

    ChoirStrings interned_strings;
    ChoirArena* string_arena;

    ChoirArena* token_arena;
};


struct CinderToken {
    CinderToken* next;
    CinderTokenKind kind;
    ChoirLocation location;
    union {
        uint64_t const_integer;
        double const_floating;
        ChoirString const_string;
        uint32_t const_char;
    };
};


#endif /* CINDER__CORE__INTERNAL_H_ */
