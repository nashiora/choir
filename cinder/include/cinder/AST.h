#ifndef CINDER__AST_H_
#define CINDER__AST_H_


#include <choir/Support.h>
#include <choir/Source.h>

#include "API.h"


typedef struct CinderToken CinderToken;


typedef enum CinderTokenKind {
#define CINDER_TOKEN(Id)  CINDER_TOKEN_##Id,
#include "TokenKindX.h"
} CinderTokenKind;

CNDAPI_ATTR CinderToken*    CNDAPI_CALL  cinderToken_GetNext               (const CinderToken* tok);
CNDAPI_ATTR CinderTokenKind CNDAPI_CALL  cinderToken_GetKind               (const CinderToken* tok);
CNDAPI_ATTR ChoirLocation   CNDAPI_CALL  cinderToken_GetLocation           (const CinderToken* tok);
CNDAPI_ATTR ChoirString     CNDAPI_CALL  cinderToken_GetSpelling           (const CinderToken* tok);
CNDAPI_ATTR ChoirBool       CNDAPI_CALL  cinderToken_IsIdentifier          (const CinderToken* tok);
CNDAPI_ATTR ChoirBool       CNDAPI_CALL  cinderToken_IsPunctuator          (const CinderToken* tok);
CNDAPI_ATTR ChoirBool       CNDAPI_CALL  cinderToken_IsKeyword             (const CinderToken* tok);
CNDAPI_ATTR ChoirBool       CNDAPI_CALL  cinderToken_SpellingEquals        (const CinderToken* tok, const char* spelling);
CNDAPI_ATTR ChoirBool       CNDAPI_CALL  cinderToken_IsIdentifierSpelling  (const CinderToken* tok, const char* spelling);
CNDAPI_ATTR ChoirBool       CNDAPI_CALL  cinderToken_IsPunctuatorSpelling  (const CinderToken* tok, const char* spelling);
CNDAPI_ATTR ChoirBool       CNDAPI_CALL  cinderToken_IsKeywordSpelling     (const CinderToken* tok, const char* spelling);
CNDAPI_ATTR uint64_t        CNDAPI_CALL  cinderToken_GetConstIntegerValue  (const CinderToken* tok);
CNDAPI_ATTR double          CNDAPI_CALL  cinderToken_GetConstFloatingValue (const CinderToken* tok);
CNDAPI_ATTR ChoirString     CNDAPI_CALL  cinderToken_GetConstStringValue   (const CinderToken* tok);
CNDAPI_ATTR uint32_t        CNDAPI_CALL  cinderToken_GetConstCharValue     (const CinderToken* tok);


#endif /* CINDER__AST_H_ */
