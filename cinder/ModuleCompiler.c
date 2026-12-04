#include <inttypes.h>
#include <stddefer.h>

#include <choir/Core.h>
#include <choir/Source.h>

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
    // fprintf(stderr, "Hello, " CHOIR_STR_FMT "!\n", CHOIR_STR_ARG(args->invoked_as));

    const ChoirAllocator* allocator = choirLibCAllocator();

    CinderTranslationUnit* unit = cinderTranslationUnit_Create(allocator);
    defer cinderTranslationUnit_Destroy(unit);

    ChoirDiagnostics* diags = cinderTranslationUnit_GetDiagnostics(unit);

    ChoirSourceManager* source_manager;
    if (CHOIR_OK != choirSourceManager_Create(allocator, &source_manager)) {
        return false;
    }
    defer choirSourceManager_Destroy(source_manager);

    const char* file_path_cstr = "./examples/hello.cnd";

    ChoirSource* source;
    if (CHOIR_OK != choirSourceManager_GetSourceFromFile(source_manager, file_path_cstr, &source)) {
        return false;
    }

    CinderToken* toks = cinderTokenizeSource(unit, source);
    for (CinderToken* tok = toks; tok != nullptr && tok->kind != CINDER_TOKEN_EOF; tok = tok->next) {
        CinderTokenKind kind = tok->kind;
        const char* kind_name = cinderTokenKind_GetName(kind);
        ChoirLocation loc = tok->location;
        ChoirString spelling = cinderToken_GetSpelling(tok);
        choirDiag_Issue(diags, CHOIR_DIAG_NOTE, loc, "%18s [" CHOIR_STR_FMT "]", kind_name, CHOIR_STR_ARG(spelling));
        if (kind == CINDER_TOKEN_CONST_INTEGER) {
            uint64_t integer_value = tok->const_integer;
            choirDiag_Issue(diags, CHOIR_DIAG_NOTE, loc, "%13cvalue = %" PRIu64 " (hex %X)", ' ', integer_value, integer_value);
        }
    }

    return true;
}
