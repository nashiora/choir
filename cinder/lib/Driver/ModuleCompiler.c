#include <inttypes.h>
#include <stdio.h>
#include <stddefer.h>

#include <choir/Core.h>
#include <choir/Source.h>

#include <cinder/API.h>
#include <cinder/Core.h>
#include <cinder/Driver.h>
#include <cinder/FrontEnd.h>

#include "Internal.h"


static CinderResult
_cinderDriver_ParseModuleCompilerArgs (CinderDriverModuleCompilerArgs* args, int argc, char** argv)
{
    args->invoked_as = SHIFT();
    return CINDER_OK;
}


CNDAPI_ATTR CinderResult CNDAPI_CALL
cinderDriver_ModuleCompiler (int argc, char** argv)
{
    CinderDriverModuleCompilerArgs args = {0};
    CinderResult result = _cinderDriver_ParseModuleCompilerArgs(&args, argc, argv);
    if (result != CINDER_OK) return result;
    return _cinderDriver_ModuleCompiler(&args);
}


CNDAPI_ATTR CinderResult CNDAPI_CALL
_cinderDriver_ModuleCompiler (const CinderDriverModuleCompilerArgs* args)
{
    // fprintf(stderr, "Hello, " CHOIR_STR_FMT "!\n", CHOIR_STR_ARG(args->invoked_as));

    const ChoirAllocator* allocator = choirLibCAllocator();

    CinderTranslationUnit* unit = cinderTranslationUnit_Create(allocator);
    defer cinderTranslationUnit_Destroy(unit);

    ChoirDiagnostics* diags = cinderTranslationUnit_GetDiagnostics(unit);

    ChoirSourceManager* source_manager;
    if (CHOIR_OK != choirSourceManager_Create(allocator, &source_manager)) {
        return CINDER_ERROR;
    }
    defer choirSourceManager_Destroy(source_manager);

    const char* file_path_cstr = "./examples/hello.cnd";

    ChoirSource* source;
    if (CHOIR_OK != choirSourceManager_GetSourceFromFile(source_manager, file_path_cstr, &source)) {
        return CINDER_ERROR;
    }

    CinderToken* toks = cinderTokenizeSource(unit, source);
    for (CinderToken* tok = toks; tok != nullptr && cinderToken_GetKind(tok) != CINDER_TOKEN_EOF; tok = cinderToken_GetNext(tok)) {
        CinderTokenKind kind = cinderToken_GetKind(tok);
        const char* kind_name = cinderTokenKind_GetName(kind);
        ChoirLocation loc = cinderToken_GetLocation(tok);
        ChoirString spelling = cinderToken_GetSpelling(tok);
        choirDiag_Issue(diags, CHOIR_DIAG_NOTE, loc, "%10s [" CHOIR_STR_FMT "]", kind_name, CHOIR_STR_ARG(spelling));
        if (kind == CINDER_TOKEN_CONST_INTEGER) {
            uint64_t integer_value = cinderToken_GetConstIntegerValue(tok);
            choirDiag_Issue(diags, CHOIR_DIAG_NOTE, loc, "  const_integer = %" PRIu64 " (hex %X)", integer_value, integer_value);
        }
    }

    return CINDER_OK;
}
