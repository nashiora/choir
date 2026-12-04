#ifndef CINDER__CORE_H_
#define CINDER__CORE_H_


#include <choir/Core.h>
#include <choir/Support.h>
#include <choir/Source.h>

#include "API.h"


typedef uint64_t CinderId;

typedef struct CinderTranslationUnit CinderTranslationUnit;
typedef struct CinderToken CinderToken;


typedef enum CinderTokenKind {
#define CINDER_TOKEN(Id)  CINDER_TOKEN_##Id,
#include "TokenKindX.h"
} CinderTokenKind;


CHAPI_ATTR const char*             CHAPI_CALL   cinderLibraryVersionString           (CNDAPI_VOID);

CNDAPI_ATTR CinderTranslationUnit* CNDAPI_CALL  cinderTranslationUnit_Create         (const ChoirAllocator* allocator);
CNDAPI_ATTR void                   CNDAPI_CALL  cinderTranslationUnit_Destroy        (CinderTranslationUnit* unit);
CNDAPI_ATTR ChoirDiagnostics*      CNDAPI_CALL  cinderTranslationUnit_GetDiagnostics (CinderTranslationUnit* unit);

CNDAPI_ATTR const char*            CNDAPI_CALL  cinderTokenKind_GetName              (CinderTokenKind kind);

CNDAPI_ATTR CinderToken*           CNDAPI_CALL  cinderToken_GetNext                  (const CinderToken* tok);
CNDAPI_ATTR ChoirLocation          CNDAPI_CALL  cinderToken_GetLocation              (const CinderToken* tok);
CNDAPI_ATTR CinderTokenKind        CNDAPI_CALL  cinderToken_GetKind                  (const CinderToken* tok);
CNDAPI_ATTR ChoirBool              CNDAPI_CALL  cinderToken_IsIdentifier             (const CinderToken* tok);
CNDAPI_ATTR ChoirString            CNDAPI_CALL  cinderToken_GetSpelling              (const CinderToken* tok);
CNDAPI_ATTR ChoirBool              CNDAPI_CALL  cinderToken_IsKeyword                (const CinderToken* tok);
CNDAPI_ATTR ChoirBool              CNDAPI_CALL  cinderToken_IsPunctuator             (const CinderToken* tok);
CNDAPI_ATTR ChoirBool              CNDAPI_CALL  cinderToken_IsIdentifierSpelling     (const CinderToken* tok, const char* spelling);
CNDAPI_ATTR ChoirBool              CNDAPI_CALL  cinderToken_SpellingEquals           (const CinderToken* tok, const char* spelling);
CNDAPI_ATTR ChoirBool              CNDAPI_CALL  cinderToken_IsKeywordSpelling        (const CinderToken* tok, const char* spelling);
CNDAPI_ATTR ChoirBool              CNDAPI_CALL  cinderToken_IsPunctuatorSpelling     (const CinderToken* tok, const char* spelling);
CNDAPI_ATTR double                 CNDAPI_CALL  cinderToken_GetConstFloatingValue    (const CinderToken* tok);
CNDAPI_ATTR uint64_t               CNDAPI_CALL  cinderToken_GetConstIntegerValue     (const CinderToken* tok);
CNDAPI_ATTR uint32_t               CNDAPI_CALL  cinderToken_GetConstCharValue        (const CinderToken* tok);
CNDAPI_ATTR ChoirString            CNDAPI_CALL  cinderToken_GetConstStringValue      (const CinderToken* tok);

/* and all the 'wrapper' diagnostic calls can go down here at the bottom. */

CNDAPI_ATTR void CNDAPI_CALL  cinderDiag_UnexpectedCharacterInSource   (CinderTranslationUnit* unit, CinderToken* tok, int32_t c);
CNDAPI_ATTR void CNDAPI_CALL  cinderDiag_UnfinishedBlockComment        (CinderTranslationUnit* unit, CinderToken* tok, uint32_t nesting);
// CNDAPI_ATTR void CNDAPI_CALL  cinderDiag_TooManyRomanDigitsInARow      (CinderTranslationUnit* unit, CinderToken* tok, char digit_char);
CNDAPI_ATTR void CNDAPI_CALL  cinderDiag_RomanNumeralDigitsOutOfOrder  (CinderTranslationUnit* unit, CinderToken* tok, int32_t prev_digit, int32_t next_digit);
CNDAPI_ATTR void CNDAPI_CALL  cinderDiag_ExtraCharactersInRomanNumeral (CinderTranslationUnit* unit, CinderToken* tok, int32_t c);
CNDAPI_ATTR void CNDAPI_CALL  cinderDiag_InvalidRadixForNumber         (CinderTranslationUnit* unit, CinderToken* tok, uint64_t radix);
CNDAPI_ATTR void CNDAPI_CALL  cinderDiag_InvalidDigitInRadix           (CinderTranslationUnit* unit, CinderToken* tok, int32_t c, uint64_t radix);
CNDAPI_ATTR void CNDAPI_CALL  cinderDiag_TrailingUnderscoreInNumber    (CinderTranslationUnit* unit, CinderToken* tok);

#endif /* CINDER__CORE_H_ */
