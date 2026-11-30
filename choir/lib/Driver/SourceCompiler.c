#include <stdcountof.h>
#include <stddefer.h>
#include <stdio.h>

#include <choir/Core.h>
#include <choir/Driver.h>
#include <choir/Source.h>
#include <choir/Target.h>

#include "../src/version.h"


CHAPI_ATTR ChoirResult CHAPI_CALL
choirDriver_SourceCompiler (int argc, char** argv)
{
    ChoirResult result = CHOIR_ERROR;

    fprintf(stderr, "Hello, Choir driver!\n");

    const char* target_triple_string = "x86_64-windows";
    ChoirTriple triple;
    CHOIR_TRY(choirTriple_Parse(target_triple_string, &triple));
    fprintf(stderr, CHOIR_STR_FMT " -> ", CHOIR_STR_ARG(triple.data));
    fflush(stderr);

    for (size_t i = 0; i < countof(triple.normal_pieces); i++) {
        ChoirString piece = triple.normal_pieces[i];
        if (piece.count == 0) break;
        if (i > 0) fputc('-', stderr);
        fprintf(stderr, CHOIR_STR_FMT, CHOIR_STR_ARG(piece));
    }
    fputc('\n', stderr);

    const ChoirAllocator* allocator = choirLibCAllocator();
    choirAssert(allocator != NULL);

    ChoirContext* context;
    CHOIR_TRY(choirContext_Create(allocator, &context));
    defer choirContext_Destroy(context);

    ChoirModule* module;
    CHOIR_TRY(choirModule_Create(context, "test_module", &module));

    ChoirType* type_ptr = choirPointerType(context);
    ChoirType* type_int32 = choirInt32Type(context);

    /*
    ChoirSourceManager* source_manager;
    CHOIR_TRY(choirSourceManager_Create(allocator, &source_manager));
    choirAssert(source_manager != NULL);

    ChoirSource* source;
    CHOIR_TRY(choirSourceManager_GetSourceFromFile(source_manager, "choir/src/choir.c", &source));
    choirAssert(source != NULL);

    ChoirString source_name = choirSource_GetName(source);
    ChoirString source_text = choirSource_GetText(source);

    fprintf(stderr, "// " CHOIR_STR_FMT "\n" CHOIR_STR_FMT "\n", CHOIR_STR_ARG(source_name), CHOIR_STR_ARG(source_text));
    */

success:;
    result = CHOIR_OK;

fail:;
    return result;
}
