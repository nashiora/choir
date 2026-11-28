// TODO(local): remove libc assert.h
#include <assert.h>

#include <choir/Core.h>

#include "Internal.h"


CHAPI_ATTR ChoirResult CHAPI_CALL
choirModule_Create (ChoirContext* context, const char* module_name, ChoirModule** out_module)
{
    if (out_module == nullptr) return CHOIR_NULL_OUT_PARAMETER;
    if (context == nullptr) return CHOIR_INVALID_PARAMETER;

    ChoirString name;
    if (module_name == nullptr) {
        name = (ChoirString) {0};
    } else name = choirString(module_name);

    ChoirModule* module = choirArena_Alloc(context->handle_arena, sizeof(*module));
    *module = (ChoirModule) {
        .context = context,
        .name = name,
    };

    choirDa_Push(&context->modules, module);

    return CHOIR_OK;
}


void CHAPI_CALL
_choirModule_Deinit (ChoirModule* module)
{
    if (module == nullptr) return;
}


CHAPI_ATTR ChoirString CHAPI_CALL
choirModule_GetName (ChoirModule* module)
{
    if (module == nullptr) return (ChoirString) {0};
    return module->name;
}
