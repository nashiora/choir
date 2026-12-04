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


CinderString
cinderToken_GetSpelling (const CinderToken* tok)
{
    if (tok == nullptr) return CINDER_STR_EMPTY;
    return cinderLocation_GetSpelling(tok->location);
}


bool
cinderToken_SpellingEquals (const CinderToken* tok, const char* spelling)
{
    if (tok == nullptr) return false;
    CinderString tok_spelling = cinderLocation_GetSpelling(tok->location);
    return cinderString_EqualsCString(tok_spelling, spelling);
}


bool
cinderToken_IsIdentifierSpelling (const CinderToken* tok, const char* spelling)
{
    if (tok == nullptr || tok->kind != CINDER_TOKEN_IDENT) return false;
    CinderString tok_spelling = cinderLocation_GetSpelling(tok->location);
    return cinderString_EqualsCString(tok_spelling, spelling);
}


bool
cinderToken_IsPunctuatorSpelling (const CinderToken* tok, const char* spelling)
{
    if (tok == nullptr || tok->kind != CINDER_TOKEN_PUNCT) return false;
    CinderString tok_spelling = cinderLocation_GetSpelling(tok->location);
    return cinderString_EqualsCString(tok_spelling, spelling);
}


bool
cinderToken_IsKeywordSpelling (const CinderToken* tok, const char* spelling)
{
    if (tok == nullptr || tok->kind != CINDER_TOKEN_KEYWORD) return false;
    CinderString tok_spelling = cinderLocation_GetSpelling(tok->location);
    return cinderString_EqualsCString(tok_spelling, spelling);
}
