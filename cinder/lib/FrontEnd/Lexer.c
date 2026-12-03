#include <ctype.h>
#include <limits.h>
#include <string.h>

#include <choir/Support.h>
#include <choir/Source.h>

#include <cinder/Core.h>
#include <cinder/FrontEnd.h>

#include "Internal.h"
#include "../Core/Internal.h"


typedef struct CinderLexer {
    CinderTranslationUnit* unit;
    const ChoirSource* source;
    const char* source_begin;
} CinderLexer;


static void CNDAPI_CALL  _cinderReadToken_RomanNumeral (CinderLexer* lexer, CinderToken* tok, const char** rest, const char* cur);


static CinderToken* CNDAPI_CALL
_cinderReadToken (CinderLexer* lexer, const char** rest, const char* cur)
{
    CinderToken* tok = choirArena_Alloc(lexer->unit->token_arena, sizeof(*tok));
    *tok = (CinderToken) {
        .kind = CINDER_TOKEN_INVALID,
        .location.source = lexer->source,
        .location.length = 1,
    };
retrytok:;
    tok->location.offset = cur - lexer->source_begin;

    if (*cur == 0) {
        tok->kind = CINDER_TOKEN_EOF;
        return tok;
    }

    if (isspace(*cur)) {
        while (*cur != 0 && isspace(*cur)) {
            cur++;
        }
        goto retrytok;
    }

    if (0 == strncmp(cur, "//", 2)) {
        cur += 2;
        while (*cur != 0 && *cur != '\n') {
            cur++;
        }
        goto retrytok;
    }

    if (0 == strncmp(cur, "/*", 2)) {
        tok->location.length = 2;
        uint32_t nesting = 1;
        cur += 2;
        while (nesting > 0 && *cur != 0) {
            if (0 == strncmp(cur, "/*", 2)) {
                nesting++;
                cur += 2;
            } else if (0 == strncmp(cur, "*/", 2)) {
                nesting--;
                cur += 2;
            } else {
                cur++;
            }
        }
        if (nesting != 0) {
            cinderDiag_UnfinishedBlockComment(lexer->unit, tok, nesting);
        }
        goto retrytok;
    }

readtok:;
    if (0 == strncmp(cur, "r#", 2) || 0 == strncmp(cur, "R#", 2) /* || 0 == strncmp(cur, "0r", 2) || 0 == strncmp(cur, "0R", 2) */) {
        cur += 2;
        _cinderReadToken_RomanNumeral(lexer, tok, &cur, cur);
        goto endtok;
    }

endtok:;
    choirAssert(tok->kind != CINDER_TOKEN_INVALID);
    tok->location.length = (cur - lexer->source_begin) - tok->location.offset;
    choirAssert(tok->location.length > 0);

    *rest = cur;
    return tok;
}


CNDAPI_ATTR CinderToken* CNDAPI_CALL
cinderTokenizeSource (CinderTranslationUnit* unit, const ChoirSource* source)
{
    CinderToken head = { .kind = CINDER_TOKEN_INVALID };
    CinderToken* cur = &head;

    ChoirString source_text = choirSource_GetText(source);
    CinderLexer lexer = {
        .unit = unit,
        .source = source,
        .source_begin = source_text.data,
    };

    // it's hard to assert "safely", but we know the internals of Choir guarantee (at least) one NUL terminator in source text buffers.
    // basically, we promise this is not a buffer overrun and the assert is to document that that assumption holds.
    const char* source_cur = source_text.data;
    choirAssert(source_cur[source_text.count] == 0);

    // once the token read returns an EOF, this will exit for us.
    while (cur->kind != CINDER_TOKEN_EOF) {
        const char* token_begin = source_cur;
        CinderToken* tok = _cinderReadToken(&lexer, &source_cur, source_cur);
        choirAssert(tok != nullptr);
        choirAssert(tok->kind != CINDER_TOKEN_INVALID);
        if (tok->kind != CINDER_TOKEN_EOF) choirAssert(token_begin < source_cur);
        cur = cur->next = tok;
    }

    return head.next;
}


static void CNDAPI_CALL
_cinderReadToken_RomanNumeral (CinderLexer* lexer, CinderToken* tok, const char** rest, const char* cur)
{
    static struct roman_info {
        uint64_t digit_value;
        int tier;
    } roman_digits[CHAR_MAX] = {
        ['i'] = { .digit_value =    1, .tier = 1, },
        ['I'] = { .digit_value =    1, .tier = 1, },
        ['v'] = { .digit_value =    5, .tier = 2, },
        ['V'] = { .digit_value =    5, .tier = 2, },
        ['x'] = { .digit_value =   10, .tier = 3, },
        ['X'] = { .digit_value =   10, .tier = 3, },
        ['l'] = { .digit_value =   50, .tier = 4, },
        ['L'] = { .digit_value =   50, .tier = 4, },
        ['c'] = { .digit_value =  100, .tier = 5, },
        ['C'] = { .digit_value =  100, .tier = 5, },
        ['d'] = { .digit_value =  500, .tier = 6, },
        ['D'] = { .digit_value =  500, .tier = 6, },
        ['m'] = { .digit_value = 1000, .tier = 7, },
        ['M'] = { .digit_value = 1000, .tier = 7, },
    };

    // the tier for the 'M' digit, the maximal digit.
    static const int max_tier = 7;

    uint64_t integer_value = 0;
    struct roman_info cur_info, next_info;

    while (*cur != 0 && (cur_info = roman_digits[*cur], cur_info.digit_value != 0)) {
        char digit = *cur++;
        uint64_t digit_value = cur_info.digit_value;
        int tier = cur_info.tier;

        // operate on all sequences of like digits at the same time, since we allow arbitrary runs of digits and lookahead is not feasible otherwise.
        uint64_t run_value = digit_value;
        while (*cur != 0 && roman_digits[*cur].digit_value == digit_value) {
            run_value += digit_value;
            cur++;
        }

        if (*cur != 0 && (next_info = roman_digits[*cur], next_info.digit_value != 0)) {
            char next_digit = *cur;
            int next_tier = next_info.tier;
            if ((tier == next_tier - 2 || tier == next_tier - 1) && (tier == 1 || tier == 3 || tier == 5)) {
                // if this tier is a power of ten (I, X, C) and if the next tier is within the next power of ten (I -> V or X, X -> C, M or C -> M), treat this as subtractive.
                integer_value -= run_value;
            } else if (next_tier > tier) {
                // we could potentially allow this, but it may be the most confusing of non-standard extensions to allow.
                // if the next tier is greater than the current tier and we are not in subtractive mode, the digits are out of order and this is an error.
                // for the sake of tracking potentially-intended integer values and reporting notes on the correct/standard form later, we'll still consider this additive.
                integer_value += run_value;
                cinderDiag_RomanNumeralDigitsOutOfOrder(lexer->unit, tok, digit, next_digit);
            } else {
                // otherwise this is additive.
                integer_value += run_value;
            }
        } else {
            // if this is the last run of digits, it is additive.
            integer_value += run_value;
        }
    }

    if (*cur != 0 && isalnum(*cur)) {
        cinderDiag_ExtraCharactersInRomanNumeral(lexer->unit, tok, *cur);
    }

    tok->kind = CINDER_TOKEN_CONST_INTEGER;
    tok->const_integer = integer_value;
    *rest = cur;
}
