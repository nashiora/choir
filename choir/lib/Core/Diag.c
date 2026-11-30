#include <inttypes.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>

#include "Internal.h"


CHAPI_ATTR ChoirDiagnostics* CHAPI_CALL
choirDiagnostics_Create (const ChoirAllocator* allocator)
{
    if (allocator == nullptr) {
        allocator = choirLibCAllocator();
    }

    ChoirDiagnostics* diags = choirAlloc(allocator, sizeof(*diags));
    choirAssert(diags != nullptr);

    *diags = (ChoirDiagnostics) {
        .allocator = allocator,
        .diag_use_color = true,
        .diag_loc_format = CHOIR_DIAG_LOC_COLON_LINE_COLUMN,
    };

    return diags;
}


CHAPI_ATTR void CHAPI_CALL
choirDiagnostics_Destroy (ChoirDiagnostics* diags)
{
    if (diags == nullptr) return;

    const ChoirAllocator* alloc = diags->allocator;
    choirAssert(alloc != nullptr);

    choirDealloc(alloc, diags);
}


CHAPI_ATTR void
choirDiag_Issue (ChoirDiagnostics* diags, ChoirDiagnosticKind kind, ChoirLocation location, const char* format, ...)
{
    if (diags == nullptr) return;
    if (kind == CHOIR_DIAG_IGNORED) return;
    if (format == nullptr) return;

    static const char* diag_names[] = {
        [CHOIR_DIAG_NOTE]    = "note",
        [CHOIR_DIAG_WARNING] = "warning",
        [CHOIR_DIAG_ERROR]   = "error",
        [CHOIR_DIAG_FATAL]   = "fatal error",
    };

    static const char* color_bright = "\x1B[97m";
    static const char* color_reset = "\x1B[0m";
    static const char* diag_colors[] = {
        [CHOIR_DIAG_NOTE]    = "\x1B[32m",
        [CHOIR_DIAG_WARNING] = "\x1B[35m",
        [CHOIR_DIAG_ERROR]   = "\x1B[31m",
        [CHOIR_DIAG_FATAL]   = "\x1B[31m",
    };

    ChoirBool use_color = diags->diag_use_color;
    ChoirLocationInfo locinfo = choirLocation_SeekInfo(location);

    if (locinfo.source != nullptr) {
        ChoirString source_name = choirSource_GetName(location.source);
        if (use_color) fprintf(stderr, "%s", color_bright);
        fprintf(stderr, CHOIR_STR_FMT, CHOIR_STR_ARG(source_name));
        switch (diags->diag_loc_format) {
            default: break;
            case CHOIR_DIAG_LOC_COLON_LINE:        fprintf(stderr, ":%" PRIu64, locinfo.line); break;
            case CHOIR_DIAG_LOC_COLON_LINE_COLUMN: fprintf(stderr, ":%" PRIu64 ":%" PRIu64, locinfo.line, locinfo.column); break;
            case CHOIR_DIAG_LOC_PAREN_LINE:        fprintf(stderr, "(%" PRIu64 ")", locinfo.line); break;
            case CHOIR_DIAG_LOC_PAREN_LINE_COLUMN: fprintf(stderr, "(%" PRIu64 ", %" PRIu64 ")", locinfo.line, locinfo.column); break;
            case CHOIR_DIAG_LOC_OFFSET:            fprintf(stderr, "[%zu]", locinfo.offset); break;
            case CHOIR_DIAG_LOC_OFFSET_LENGTH:     fprintf(stderr, "[%zu, %zu]", locinfo.offset, locinfo.length); break;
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

    if (kind >= CHOIR_DIAG_FATAL) {
        exit(1);
    }
}
