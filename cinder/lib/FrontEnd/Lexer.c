#include <ctype.h>
#include <limits.h>
#include <stdcountof.h>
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


static ChoirString _cinderKeywords[] = {
    CHOIR_STR_CONST("__ffi_char"),
    CHOIR_STR_CONST("__ffi_int"),
    CHOIR_STR_CONST("__ffi_isize"),
    CHOIR_STR_CONST("__ffi_long"),
    CHOIR_STR_CONST("__ffi_longlong"),
    CHOIR_STR_CONST("__ffi_ptrdiff"),
    CHOIR_STR_CONST("__ffi_schar"),
    CHOIR_STR_CONST("__ffi_short"),
    CHOIR_STR_CONST("__ffi_size"),
    CHOIR_STR_CONST("__ffi_swchar"),
    CHOIR_STR_CONST("__ffi_uchar"),
    CHOIR_STR_CONST("__ffi_uint"),
    CHOIR_STR_CONST("__ffi_ulong"),
    CHOIR_STR_CONST("__ffi_ulonglong"),
    CHOIR_STR_CONST("__ffi_ushort"),
    CHOIR_STR_CONST("__ffi_uwchar"),
    CHOIR_STR_CONST("__ffi_wchar"),
    CHOIR_STR_CONST("alignas"),
    CHOIR_STR_CONST("alignof"),
    CHOIR_STR_CONST("asm"),
    CHOIR_STR_CONST("assert"),
    CHOIR_STR_CONST("bool"),
    CHOIR_STR_CONST("break"),
    CHOIR_STR_CONST("case"),
    CHOIR_STR_CONST("cast"),
    CHOIR_STR_CONST("catch"),
    CHOIR_STR_CONST("char"),
    CHOIR_STR_CONST("const"),
    // CHOIR_STR_CONST("constexpr"),
    CHOIR_STR_CONST("continue"),
    CHOIR_STR_CONST("countof"),
    CHOIR_STR_CONST("default"),
    CHOIR_STR_CONST("defer"),
    CHOIR_STR_CONST("delete"),
    CHOIR_STR_CONST("discard"),
    CHOIR_STR_CONST("do"),
    CHOIR_STR_CONST("double"),
    CHOIR_STR_CONST("else"),
    CHOIR_STR_CONST("ensures"),
    CHOIR_STR_CONST("enum"),
    CHOIR_STR_CONST("extern"),
    CHOIR_STR_CONST("export"),
    CHOIR_STR_CONST("fallthrough"),
    CHOIR_STR_CONST("false"),
    CHOIR_STR_CONST("fault"),
    CHOIR_STR_CONST("float"),
    CHOIR_STR_CONST("for"),
    CHOIR_STR_CONST("foreign"),
    CHOIR_STR_CONST("function"),
    CHOIR_STR_CONST("goto"),
    CHOIR_STR_CONST("if"),
    CHOIR_STR_CONST("import"),
    CHOIR_STR_CONST("inline"),
    CHOIR_STR_CONST("int"),
    // CHOIR_STR_CONST("isz"),
    CHOIR_STR_CONST("long"),
    CHOIR_STR_CONST("module"),
    CHOIR_STR_CONST("nameof"),
    CHOIR_STR_CONST("new"),
    // CHOIR_STR_CONST("nil"),
    CHOIR_STR_CONST("null"),
    // CHOIR_STR_CONST("nullptr"),
    CHOIR_STR_CONST("offsetof"),
    CHOIR_STR_CONST("operator"),
    CHOIR_STR_CONST("rankof"),
    CHOIR_STR_CONST("register"),
    CHOIR_STR_CONST("return"),
    CHOIR_STR_CONST("requires"),
    CHOIR_STR_CONST("short"),
    // CHOIR_STR_CONST("signed"),
    CHOIR_STR_CONST("sizeof"),
    CHOIR_STR_CONST("static"),
    CHOIR_STR_CONST("static_assert"),
    CHOIR_STR_CONST("struct"),
    CHOIR_STR_CONST("switch"),
    CHOIR_STR_CONST("sz"),
    CHOIR_STR_CONST("template"),
    CHOIR_STR_CONST("test"),
    CHOIR_STR_CONST("thread_local"),
    CHOIR_STR_CONST("throw"),
    CHOIR_STR_CONST("throws"),
    CHOIR_STR_CONST("true"),
    CHOIR_STR_CONST("try"),
    CHOIR_STR_CONST("typedef"),
    CHOIR_STR_CONST("typeof"),
    CHOIR_STR_CONST("typeof_unqual"),
    CHOIR_STR_CONST("uchar"),
    CHOIR_STR_CONST("uint"),
    CHOIR_STR_CONST("ulong"),
    CHOIR_STR_CONST("uncreachable"),
    CHOIR_STR_CONST("ushort"),
    CHOIR_STR_CONST("usz"),
    CHOIR_STR_CONST("union"),
    // CHOIR_STR_CONST("unsigned"),
    CHOIR_STR_CONST("varargs"),
    CHOIR_STR_CONST("variant"),
    CHOIR_STR_CONST("void"),
    CHOIR_STR_CONST("volatile"),
    CHOIR_STR_CONST("while"),
    CHOIR_STR_CONST("xyzzy"),
    CHOIR_STR_CONST("yield"),
};


typedef enum CinderAlnumTokenClass {
    CINDER_ALNUM_CLASS_IDENT_OR_KEYWORD,
    CINDER_ALNUM_CLASS_INTEGER,
    CINDER_ALNUM_CLASS_RADIX_INTEGER,
    CINDER_ALNUM_CLASS_FLOATING,
    CINDER_ALNUM_CLASS_RADIX_FLOATING,
} CinderAlnumTokenClass;

static CinderAlnumTokenClass CNDAPI_CALL  _cinderLexer_ClassifyAlnumToken (CinderLexer* lexer, const char* cur);

static void                  CNDAPI_CALL  _cinderReadToken_RomanNumeral   (CinderLexer* lexer, CinderToken* tok, const char** rest, const char* cur);
static void                  CNDAPI_CALL  _cinderReadToken_IdentOrKeyword (CinderLexer* lexer, CinderToken* tok, const char** rest, const char* cur);
static void                  CNDAPI_CALL  _cinderReadToken_Integer        (CinderLexer* lexer, CinderToken* tok, const char** rest, const char* cur);
static void                  CNDAPI_CALL  _cinderReadToken_RadixInteger   (CinderLexer* lexer, CinderToken* tok, const char** rest, const char* cur);
static void                  CNDAPI_CALL  _cinderReadToken_Floating       (CinderLexer* lexer, CinderToken* tok, const char** rest, const char* cur);
static void                  CNDAPI_CALL  _cinderReadToken_RadixFloating  (CinderLexer* lexer, CinderToken* tok, const char** rest, const char* cur);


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
    const char* begin = cur;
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

    if (isalnum(*cur) || *cur == '_') {
        CinderAlnumTokenClass tok_class = _cinderLexer_ClassifyAlnumToken(lexer, cur);
        const char* cur_check = cur;
        switch (tok_class) {
            case CINDER_ALNUM_CLASS_IDENT_OR_KEYWORD: _cinderReadToken_IdentOrKeyword(lexer, tok, &cur, cur); break;
            case CINDER_ALNUM_CLASS_INTEGER:          _cinderReadToken_Integer       (lexer, tok, &cur, cur); break;
            case CINDER_ALNUM_CLASS_RADIX_INTEGER:    _cinderReadToken_RadixInteger  (lexer, tok, &cur, cur); break;
            case CINDER_ALNUM_CLASS_FLOATING:         _cinderReadToken_Floating      (lexer, tok, &cur, cur); break;
            case CINDER_ALNUM_CLASS_RADIX_FLOATING:   _cinderReadToken_RadixFloating (lexer, tok, &cur, cur); break;
            default: choirAssertF(false, "unexpected alnum token class %d in Cinder lexer", (int) tok_class); break;
        }
        choirAssert(cur > cur_check);
        goto endtok;
    }

    if (ispunct(*cur)) {
        cur++;
        tok->kind = CINDER_TOKEN_PUNCT;
        goto endtok;
    }

    cinderDiag_UnexpectedCharacterInSource(lexer->unit, tok, *cur);

endtok:;
    choirAssert(tok->kind != CINDER_TOKEN_INVALID);
    tok->location.length = cur - begin;
    choirAssert(tok->location.length > 0);

    if (tok->kind == CINDER_TOKEN_IDENT) {
        ChoirString spelling = cinderToken_GetSpelling(tok);
        for (size_t i = 0; i < countof(_cinderKeywords); i++) {
            ChoirString kw = _cinderKeywords[i];
            if (choirString_Equals(spelling, kw)) {
                tok->kind = CINDER_TOKEN_KEYWORD;
                break;
            }
        }
    }

    *rest = cur;
    return tok;
}


static CinderAlnumTokenClass CNDAPI_CALL
_cinderLexer_ClassifyAlnumToken (CinderLexer* lexer, const char* cur)
{
    // if it's not a digit then it's a non-digit identifier character, which is simple enough.
    if (!isdigit(*cur)) return CINDER_ALNUM_CLASS_IDENT_OR_KEYWORD;

    // skip any other digits (will still possibly be a digit regardless)
    while (isdigit(*cur)) cur++;

    // this is either a radix-specified integer or floating constant. (radix cannot contain '_', so that's specifically what we were checking for up to this point)
    if (*cur == '#') {
        cur++;
        while (*cur != 0 && (isalnum(*cur) || *cur == '_')) cur++;
        if (*cur == '.') return CINDER_ALNUM_CLASS_RADIX_FLOATING;
        return CINDER_ALNUM_CLASS_RADIX_INTEGER;
    }

    // otherwise, it's still up in the air what it actually is.
    // we've eaten up digits until this point, but just in case we're also going to eat up '_' surrounded by digits:

    // first, check if this is any number of '_' followed by a digit and continue looking for a number if so (otherwise it's an identifier).
    if (*cur == '_') goto check_underscores;

    // now, as long as we still have digits we'll attempt to skip nested underscores.
    while (isdigit(*cur)) {
        cur++;
        // we always encounter a digit first
        if (*cur == '_') {
        check_underscores:;
            cur++;
            while (*cur == '_') cur++;
            // if the underscores did not precede a digit, this is an identifier.
            if (!isdigit(*cur)) return CINDER_ALNUM_CLASS_IDENT_OR_KEYWORD;
            // NOTE(local): we don't skip the digit here, we let the loop take over again so that '1_2_3' is still recognized as a valid digit.
        }
    }

    // if this is still a digit and a '.' is encountered, this is a floating constant (even if there's no following digit, that's an error later).
    if (*cur == '.') return CINDER_ALNUM_CLASS_FLOATING;

    // if there's an alpha (or '_', but that should already be checked above) then this is now an identifier.
    if (isalpha(*cur)) return CINDER_ALNUM_CLASS_IDENT_OR_KEYWORD;

    // otherwise this should be the end of an integer.
    return CINDER_ALNUM_CLASS_INTEGER;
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


static void CNDAPI_CALL
_cinderReadToken_IdentOrKeyword (CinderLexer* lexer, CinderToken* tok, const char** rest, const char* cur)
{
    const char* begin = cur;
    while (*cur != 0 && (isalnum(*cur) || *cur == '_')) cur++;
    tok->kind = CINDER_TOKEN_IDENT;
    *rest = cur;
}


static void CNDAPI_CALL
_cinderReadToken_Integer (CinderLexer* lexer, CinderToken* tok, const char** rest, const char* cur)
{
    choirAssertM(false, "_cinderReadToken_Integer");
}


static void CNDAPI_CALL
_cinderReadToken_RadixInteger (CinderLexer* lexer, CinderToken* tok, const char** rest, const char* cur)
{
    choirAssertM(false, "_cinderReadToken_RadixInteger");
}


static void CNDAPI_CALL
_cinderReadToken_Floating (CinderLexer* lexer, CinderToken* tok, const char** rest, const char* cur)
{
    choirAssertM(false, "_cinderReadToken_Floating");
}


static void CNDAPI_CALL
_cinderReadToken_RadixFloating (CinderLexer* lexer, CinderToken* tok, const char** rest, const char* cur)
{
    choirAssertM(false, "_cinderReadToken_RadixFloating");
}
