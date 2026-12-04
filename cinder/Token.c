#include "Cinder.h"


const char*
cinderTokenKind_GetName (CinderTokenKind kind)
{
    switch (kind) {
        default: return "unknown";
#define CINDER_TOKEN(Id) case CINDER_TOKEN_##Id: return #Id;
#include "TokenKindX.h"
    }
}


ChoirString
cinderToken_GetSpelling (const CinderToken* tok)
{
    if (tok == nullptr) return CHOIR_STR_EMPTY;
    return choirLocation_GetSpelling(tok->location);
}


ChoirBool
cinderToken_SpellingEquals (const CinderToken* tok, const char* spelling)
{
    if (tok == nullptr) return CHOIR_FALSE;
    ChoirString tok_spelling = choirLocation_GetSpelling(tok->location);
    return choirString_EqualsCString(tok_spelling, spelling);
}


ChoirBool
cinderToken_IsIdentifierSpelling (const CinderToken* tok, const char* spelling)
{
    if (tok == nullptr || tok->kind != CINDER_TOKEN_IDENT) return CHOIR_FALSE;
    ChoirString tok_spelling = choirLocation_GetSpelling(tok->location);
    return choirString_EqualsCString(tok_spelling, spelling);
}


ChoirBool
cinderToken_IsPunctuatorSpelling (const CinderToken* tok, const char* spelling)
{
    if (tok == nullptr || tok->kind != CINDER_TOKEN_PUNCT) return CHOIR_FALSE;
    ChoirString tok_spelling = choirLocation_GetSpelling(tok->location);
    return choirString_EqualsCString(tok_spelling, spelling);
}


ChoirBool
cinderToken_IsKeywordSpelling (const CinderToken* tok, const char* spelling)
{
    if (tok == nullptr || tok->kind != CINDER_TOKEN_KEYWORD) return CHOIR_FALSE;
    ChoirString tok_spelling = choirLocation_GetSpelling(tok->location);
    return choirString_EqualsCString(tok_spelling, spelling);
}
