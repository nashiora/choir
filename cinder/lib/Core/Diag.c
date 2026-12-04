#include <ctype.h>
#include <inttypes.h>

#include <choir/Core.h>

#include "Internal.h"


CNDAPI_ATTR void CNDAPI_CALL
cinderDiag_UnexpectedCharacterInSource (CinderTranslationUnit* unit, CinderToken* tok, int32_t c)
{
    if (isprint(c)) choirDiag_Issue(unit->diags, CHOIR_DIAG_ERROR, tok->location, "unexpected character '%c' in source", c);
    else choirDiag_Issue(unit->diags, CHOIR_DIAG_ERROR, tok->location, "unexpected character U+%X in source", (int) c);
}


CNDAPI_ATTR void CNDAPI_CALL
cinderDiag_UnfinishedBlockComment (CinderTranslationUnit* unit, CinderToken* tok, uint32_t nesting)
{
    choirDiag_Issue(unit->diags, CHOIR_DIAG_ERROR, tok->location, "unfinished block comment (%" PRIu32 " unclosed block openings)", nesting);
}


/*
CNDAPI_ATTR void CNDAPI_CALL
cinderDiag_TooManyRomanDigitsInARow (CinderTranslationUnit* unit, CinderToken* tok, char digit_char)
{
    choirDiag_Issue(unit->diags, CHOIR_DIAG_ERROR, tok->location, "too many roman numeral digit characters '%c' in a row (max 3 except for the digit 'M')", digit_char);
}
*/


CNDAPI_ATTR void CNDAPI_CALL
cinderDiag_RomanNumeralDigitsOutOfOrder (CinderTranslationUnit* unit, CinderToken* tok, int32_t prev_digit, int32_t next_digit)
{
    choirDiag_Issue(unit->diags, CHOIR_DIAG_ERROR, tok->location, "roman numeral digits out of order (digit '%c' precedes digit '%c', a digit of greater value, without being in a subtractive position)", prev_digit, next_digit);
}


CNDAPI_ATTR void CNDAPI_CALL
cinderDiag_ExtraCharactersInRomanNumeral (CinderTranslationUnit* unit, CinderToken* tok, int32_t c)
{
    choirDiag_Issue(unit->diags, CHOIR_DIAG_ERROR, tok->location, "extra characters in roman numeral (beginning with '%c', a non-digit character)", c);
}


CNDAPI_ATTR void CNDAPI_CALL
cinderDiag_InvalidRadixForNumber (CinderTranslationUnit* unit, CinderToken* tok, uint64_t radix)
{
    choirDiag_Issue(unit->diags, CHOIR_DIAG_ERROR, tok->location, "invalid numeric base %" PRIu64 " (must be between 2 and 36 inclusive)", radix);
}


CNDAPI_ATTR void CNDAPI_CALL
cinderDiag_InvalidDigitInRadix (CinderTranslationUnit* unit, CinderToken* tok, int32_t c, uint64_t radix)
{
    choirDiag_Issue(unit->diags, CHOIR_DIAG_ERROR, tok->location, "invalid digit '%c' in base %" PRIu64, c, radix);
}


CNDAPI_ATTR void CNDAPI_CALL
cinderDiag_TrailingUnderscoreInNumber (CinderTranslationUnit* unit, CinderToken* tok)
{
    choirDiag_Issue(unit->diags, CHOIR_DIAG_ERROR, tok->location, "invalid trailing '_' in number");
}
