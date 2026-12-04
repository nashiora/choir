#ifndef CINDER__INTERNAL_H_
#define CINDER__INTERNAL_H_


#include <stdint.h>


#include <choir/Core.h>
#include <choir/Support.h>
#include <choir/Source.h>


#define SHIFT()  (argc <= 0 ? CHOIR_STR_EMPTY : (argc--, choirString(*argv++)))


typedef uint64_t CinderId;

typedef struct CinderTranslationUnit CinderTranslationUnit;
typedef struct CinderToken CinderToken;


typedef enum CinderTokenKind {
#define CINDER_TOKEN(Id)  CINDER_TOKEN_##Id,
#include "TokenKindX.h"
} CinderTokenKind;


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


typedef struct CinderDriverCCompilerArgs {
    ChoirString invoked_as;
} CinderDriverCCompilerArgs;

typedef struct CinderDriverModuleCompilerArgs {
    ChoirString invoked_as;
} CinderDriverModuleCompilerArgs;

typedef struct CinderDriverBuildToolArgs {
    ChoirString invoked_as;
} CinderDriverBuildToolArgs;


const char*             cinderLibraryVersionString           ();

CinderTranslationUnit*  cinderTranslationUnit_Create         (const ChoirAllocator* allocator);
void                    cinderTranslationUnit_Destroy        (CinderTranslationUnit* unit);
ChoirDiagnostics*       cinderTranslationUnit_GetDiagnostics (CinderTranslationUnit* unit);

const char*             cinderTokenKind_GetName              (CinderTokenKind kind);

ChoirString             cinderToken_GetSpelling              (const CinderToken* tok);
ChoirBool               cinderToken_SpellingEquals           (const CinderToken* tok, const char* spelling);
ChoirBool               cinderToken_IsIdentifierSpelling     (const CinderToken* tok, const char* spelling);
ChoirBool               cinderToken_IsKeywordSpelling        (const CinderToken* tok, const char* spelling);
ChoirBool               cinderToken_IsPunctuatorSpelling     (const CinderToken* tok, const char* spelling);

CinderToken*            cinderTokenizeSource                 (CinderTranslationUnit* unit, const ChoirSource* source);


bool                    cinderDriver_CCompiler               (const CinderDriverCCompilerArgs* args);

bool                    cinderDriver_ParseModuleCompilerArgs (CinderDriverModuleCompilerArgs* args, int argc, char** argv);
bool                    cinderDriver_ModuleCompiler          (const CinderDriverModuleCompilerArgs* args);

bool                    cinderDriver_BuildTool               (const CinderDriverBuildToolArgs* args);

/* and all the 'wrapper' diagnostic calls can go down here at the bottom. */

void  cinderDiag_UnexpectedCharacterInSource   (CinderTranslationUnit* unit, CinderToken* tok, int32_t c);
void  cinderDiag_UnfinishedBlockComment        (CinderTranslationUnit* unit, CinderToken* tok, uint32_t nesting);
// void  cinderDiag_TooManyRomanDigitsInARow      (CinderTranslationUnit* unit, CinderToken* tok, char digit_char);
void  cinderDiag_RomanNumeralDigitsOutOfOrder  (CinderTranslationUnit* unit, CinderToken* tok, int32_t prev_digit, int32_t next_digit);
void  cinderDiag_ExtraCharactersInRomanNumeral (CinderTranslationUnit* unit, CinderToken* tok, int32_t c);
void  cinderDiag_InvalidRadixForNumber         (CinderTranslationUnit* unit, CinderToken* tok, uint64_t radix);
void  cinderDiag_InvalidDigitInRadix           (CinderTranslationUnit* unit, CinderToken* tok, int32_t c, uint64_t radix);
void  cinderDiag_TrailingUnderscoreInNumber    (CinderTranslationUnit* unit, CinderToken* tok);


#endif /* CINDER__INTERNAL_H_ */
