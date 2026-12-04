#include <ctype.h>
#include <inttypes.h>

#include "Cinder.h"


CinderDiagnostics*
cinderDiagnostics_Create (const CinderAllocator* allocator)
{
    if (allocator == nullptr) {
        allocator = cinderLibCAllocator();
    }

    CinderDiagnostics* diags = cinderAlloc(allocator, sizeof(*diags));
    cinderAssert(diags != nullptr);

    *diags = (CinderDiagnostics) {
        .allocator = allocator,
        .diag_use_color = true,
        .diag_loc_format = CINDER_DIAG_LOC_COLON_LINE_COLUMN,
    };

    return diags;
}


void
cinderDiagnostics_Destroy (CinderDiagnostics* diags)
{
    if (diags == nullptr) return;

    const CinderAllocator* alloc = diags->allocator;
    cinderAssert(alloc != nullptr);

    cinderDealloc(alloc, diags);
}


void
cinderDiag_Issue (CinderDiagnostics* diags, CinderDiagnosticKind kind, CinderLocation location, const char* format, ...)
{
    if (diags == nullptr) return;
    if (kind == CINDER_DIAG_IGNORED) return;
    if (format == nullptr) return;

    static const char* diag_names[] = {
        [CINDER_DIAG_NOTE]    = "note",
        [CINDER_DIAG_WARNING] = "warning",
        [CINDER_DIAG_ERROR]   = "error",
        [CINDER_DIAG_FATAL]   = "fatal error",
    };

    static const char* color_bright = "\x1B[97m";
    static const char* color_reset = "\x1B[0m";
    static const char* diag_colors[] = {
        [CINDER_DIAG_NOTE]    = "\x1B[32m",
        [CINDER_DIAG_WARNING] = "\x1B[35m",
        [CINDER_DIAG_ERROR]   = "\x1B[31m",
        [CINDER_DIAG_FATAL]   = "\x1B[31m",
    };

    bool use_color = diags->diag_use_color;
    CinderLocationInfo locinfo = cinderLocation_SeekInfo(location);

    if (locinfo.source != nullptr) {
        CinderString source_name = location.source->name;
        if (use_color) fprintf(stderr, "%s", color_bright);
        fprintf(stderr, CINDER_STR_FMT, CINDER_STR_ARG(source_name));
        switch (diags->diag_loc_format) {
            default: break;
            case CINDER_DIAG_LOC_COLON_LINE:        fprintf(stderr, ":%" PRIu64, locinfo.line); break;
            case CINDER_DIAG_LOC_COLON_LINE_COLUMN: fprintf(stderr, ":%" PRIu64 ":%" PRIu64, locinfo.line, locinfo.column); break;
            case CINDER_DIAG_LOC_PAREN_LINE:        fprintf(stderr, "(%" PRIu64 ")", locinfo.line); break;
            case CINDER_DIAG_LOC_PAREN_LINE_COLUMN: fprintf(stderr, "(%" PRIu64 ", %" PRIu64 ")", locinfo.line, locinfo.column); break;
            case CINDER_DIAG_LOC_OFFSET:            fprintf(stderr, "[%zu]", locinfo.offset); break;
            case CINDER_DIAG_LOC_OFFSET_LENGTH:     fprintf(stderr, "[%zu, %zu]", locinfo.offset, locinfo.length); break;
        }
        fprintf(stderr, ": ");
        if (use_color) fprintf(stderr, "%s", color_reset);
    }

    if (use_color) fprintf(stderr, "%s", diag_colors[kind]);
    fprintf(stderr, "%s", diag_names[kind]);
    if (use_color) fprintf(stderr, "%s", color_reset);
    fprintf(stderr, ": ");

    va_list v;
    va_start(v, format);
    vfprintf(stderr, format, v);
    va_end(v);
    fprintf(stderr, "\n");

    if (kind >= CINDER_DIAG_FATAL) {
        exit(1);
    }
}


void
cinderDiag_UnexpectedCharacterInSource (CinderTranslationUnit* unit, CinderToken* tok, int32_t c)
{
    if (isprint(c)) cinderDiag_Issue(unit->diags, CINDER_DIAG_ERROR, tok->location, "unexpected character '%c' in source", c);
    else cinderDiag_Issue(unit->diags, CINDER_DIAG_ERROR, tok->location, "unexpected character U+%X in source", (int) c);
}


void
cinderDiag_UnfinishedBlockComment (CinderTranslationUnit* unit, CinderToken* tok, uint32_t nesting)
{
    cinderDiag_Issue(unit->diags, CINDER_DIAG_ERROR, tok->location, "unfinished block comment (%" PRIu32 " unclosed block openings)", nesting);
}


/*
void
cinderDiag_TooManyRomanDigitsInARow (CinderTranslationUnit* unit, CinderToken* tok, char digit_char)
{
    cinderDiag_Issue(unit->diags, CINDER_DIAG_ERROR, tok->location, "too many roman numeral digit characters '%c' in a row (max 3 except for the digit 'M')", digit_char);
}
*/


void
cinderDiag_RomanNumeralDigitsOutOfOrder (CinderTranslationUnit* unit, CinderToken* tok, int32_t prev_digit, int32_t next_digit)
{
    cinderDiag_Issue(unit->diags, CINDER_DIAG_ERROR, tok->location, "roman numeral digits out of order (digit '%c' precedes digit '%c', a digit of greater value, without being in a subtractive position)", prev_digit, next_digit);
}


void
cinderDiag_ExtraCharactersInRomanNumeral (CinderTranslationUnit* unit, CinderToken* tok, int32_t c)
{
    cinderDiag_Issue(unit->diags, CINDER_DIAG_ERROR, tok->location, "extra characters in roman numeral (beginning with '%c', a non-digit character)", c);
}


void
cinderDiag_InvalidRadixForNumber (CinderTranslationUnit* unit, CinderToken* tok, uint64_t radix)
{
    cinderDiag_Issue(unit->diags, CINDER_DIAG_ERROR, tok->location, "invalid numeric base %" PRIu64 " (must be between 2 and 36 inclusive)", radix);
}


void
cinderDiag_InvalidDigitInRadix (CinderTranslationUnit* unit, CinderToken* tok, int32_t c, uint64_t radix)
{
    cinderDiag_Issue(unit->diags, CINDER_DIAG_ERROR, tok->location, "invalid digit '%c' in base %" PRIu64, c, radix);
}


void
cinderDiag_TrailingUnderscoreInNumber (CinderTranslationUnit* unit, CinderToken* tok)
{
    cinderDiag_Issue(unit->diags, CINDER_DIAG_ERROR, tok->location, "invalid trailing '_' in number");
}
