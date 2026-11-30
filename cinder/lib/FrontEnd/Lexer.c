#include <ctype.h>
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
            cinderDiag_UnfinishedBlockComment(lexer->unit, tok->location, nesting);
        }
        goto retrytok;
    }

readtok:;

endtok:;
    choirAssert(tok->kind != CINDER_TOKEN_INVALID);
    tok->location.length = (cur - lexer->source_begin) - tok->location.offset;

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
        CinderToken* tok = _cinderReadToken(&lexer, &source_cur, source_cur);
        choirAssert(tok != nullptr);
        choirAssert(tok->kind != CINDER_TOKEN_INVALID);
        cur = cur->next = tok;
    }

    return head.next;
}
