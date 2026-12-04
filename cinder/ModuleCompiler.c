#include <inttypes.h>
#include <stddefer.h>

#include "Cinder.h"


bool
cinderDriver_ParseModuleCompilerArgs (CinderDriverModuleCompilerArgs* args, int argc, char** argv)
{
    args->invoked_as = SHIFT();
    return true;
}


bool
cinderDriver_ModuleCompiler (const CinderDriverModuleCompilerArgs* args)
{
    // fprintf(stderr, "Hello, " CINDER_STR_FMT "!\n", CINDER_STR_ARG(args->invoked_as));

    const CinderAllocator* allocator = cinderLibCAllocator();

    CinderTranslationUnit* unit = cinderTranslationUnit_Create(allocator);
    defer cinderTranslationUnit_Destroy(unit);

    CinderDiagnostics* diags = cinderTranslationUnit_GetDiagnostics(unit);

    CinderSourceManager* source_manager;
    if (!cinderSourceManager_Create(allocator, &source_manager)) {
        return false;
    }
    defer cinderSourceManager_Destroy(source_manager);

    const char* file_path_cstr = "./examples/hello.cnd";

    CinderSource* source;
    if (!cinderSourceManager_GetSourceFromFile(source_manager, file_path_cstr, &source)) {
        return false;
    }

    CinderToken* toks = cinderTokenizeSource(unit, source);
    for (CinderToken* tok = toks; tok != nullptr && tok->kind != CINDER_TOKEN_EOF; tok = tok->next) {
        CinderTokenKind kind = tok->kind;
        const char* kind_name = cinderTokenKind_GetName(kind);
        CinderLocation loc = tok->location;
        CinderString spelling = cinderToken_GetSpelling(tok);
        cinderDiag_Issue(diags, CINDER_DIAG_NOTE, loc, "%18s [" CINDER_STR_FMT "]", kind_name, CINDER_STR_ARG(spelling));
        if (kind == CINDER_TOKEN_CONST_INTEGER) {
            uint64_t integer_value = tok->const_integer;
            cinderDiag_Issue(diags, CINDER_DIAG_NOTE, loc, "%13cvalue = %" PRIu64 " (hex %X)", ' ', integer_value, integer_value);
        }
    }

    return true;
}
