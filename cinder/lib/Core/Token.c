#include <cinder/Core.h>

#include "Internal.h"


CNDAPI_ATTR const char* CNDAPI_CALL
cinderTokenKind_GetName (CinderTokenKind kind)
{
    switch (kind) {
        default: return "unknown";
#define CINDER_TOKEN(Id) case CINDER_TOKEN_##Id: return #Id;
#include <cinder/TokenKindX.h>
    }
}


CNDAPI_ATTR CinderToken* CNDAPI_CALL
cinderToken_GetNext (const CinderToken* tok)
{
    if (tok == nullptr) return nullptr;
    return tok->next;
}


CNDAPI_ATTR CinderTokenKind CNDAPI_CALL
cinderToken_GetKind (const CinderToken* tok)
{
    if (tok == nullptr) return CINDER_TOKEN_INVALID;
    return tok->kind;
}


CNDAPI_ATTR ChoirLocation CNDAPI_CALL
cinderToken_GetLocation (const CinderToken* tok)
{
    if (tok == nullptr) return (ChoirLocation) { 0 };
    return tok->location;
}


CNDAPI_ATTR ChoirString CNDAPI_CALL
cinderToken_GetSpelling (const CinderToken* tok)
{
    if (tok == nullptr) return CHOIR_STR_EMPTY;
    return choirLocation_GetSpelling(tok->location);
}


CNDAPI_ATTR ChoirBool CNDAPI_CALL
cinderToken_IsIdentifier (const CinderToken* tok)
{
    if (tok == nullptr) return CHOIR_FALSE;
    return tok->kind == CINDER_TOKEN_IDENT;
}


CNDAPI_ATTR ChoirBool CNDAPI_CALL
cinderToken_IsPunctuator (const CinderToken* tok)
{
    if (tok == nullptr) return CHOIR_FALSE;
    return tok->kind == CINDER_TOKEN_PUNCT;
}


CNDAPI_ATTR ChoirBool CNDAPI_CALL
cinderToken_IsKeyword (const CinderToken* tok)
{
    if (tok == nullptr) return CHOIR_FALSE;
    return tok->kind == CINDER_TOKEN_KEYWORD;
}


CNDAPI_ATTR ChoirBool CNDAPI_CALL
cinderToken_SpellingEquals (const CinderToken* tok, const char* spelling)
{
    if (tok == nullptr) return CHOIR_FALSE;
    ChoirString tok_spelling = choirLocation_GetSpelling(tok->location);
    return choirString_EqualsCString(tok_spelling, spelling);
}


CNDAPI_ATTR ChoirBool CNDAPI_CALL
cinderToken_IsIdentifierSpelling (const CinderToken* tok, const char* spelling)
{
    if (tok == nullptr || tok->kind != CINDER_TOKEN_IDENT) return CHOIR_FALSE;
    ChoirString tok_spelling = choirLocation_GetSpelling(tok->location);
    return choirString_EqualsCString(tok_spelling, spelling);
}


CNDAPI_ATTR ChoirBool CNDAPI_CALL
cinderToken_IsPunctuatorSpelling (const CinderToken* tok, const char* spelling)
{
    if (tok == nullptr || tok->kind != CINDER_TOKEN_PUNCT) return CHOIR_FALSE;
    ChoirString tok_spelling = choirLocation_GetSpelling(tok->location);
    return choirString_EqualsCString(tok_spelling, spelling);
}


CNDAPI_ATTR ChoirBool CNDAPI_CALL
cinderToken_IsKeywordSpelling (const CinderToken* tok, const char* spelling)
{
    if (tok == nullptr || tok->kind != CINDER_TOKEN_KEYWORD) return CHOIR_FALSE;
    ChoirString tok_spelling = choirLocation_GetSpelling(tok->location);
    return choirString_EqualsCString(tok_spelling, spelling);
}


CNDAPI_ATTR uint64_t CNDAPI_CALL
cinderToken_GetConstIntegerValue (const CinderToken* tok)
{
    if (tok == nullptr || tok->kind != CINDER_TOKEN_CONST_INTEGER) return 0;
    return tok->const_integer;
}


CNDAPI_ATTR double CNDAPI_CALL
cinderToken_GetConstFloatingValue (const CinderToken* tok)
{
    if (tok == nullptr || tok->kind != CINDER_TOKEN_CONST_FLOATING) return 0;
    return tok->const_floating;
}


CNDAPI_ATTR ChoirString CNDAPI_CALL
cinderToken_GetConstStringValue (const CinderToken* tok)
{
    if (tok == nullptr || tok->kind != CINDER_TOKEN_CONST_STRING) return CHOIR_STR_EMPTY;
    return tok->const_string;
}


CNDAPI_ATTR uint32_t CNDAPI_CALL
cinderToken_GetConstCharValue (const CinderToken* tok)
{
    if (tok == nullptr || tok->kind != CINDER_TOKEN_CONST_CHAR) return 0;
    return tok->const_char;
}
