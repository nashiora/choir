#include <choir/Module.h>

#include "Internal.h"

CHOIR_API ChoirModuleRef
choirModule_Create (ChoirContextRef context, const char* name)
{
    if (context == nullptr) return nullptr;
    if (name == nullptr) name = "module";
    choirAssert(context->handle_arena != nullptr);
    ChoirModuleRef module = choirArena_Alloc(context->handle_arena, sizeof(*module));
    choirAssert(module != nullptr);
    module->context = context;
    module->name = _choirContext_InternString(context, name);
    module->functions.allocator = context->allocator;
    choirDa_Push(&context->modules, module);
    return module;
}

void
_choirModule_Deinit (ChoirModuleRef module)
{
    choirAssert(module != nullptr);
    choirDa_Dealloc(&module->functions);
}

CHOIR_API ChoirFunctionRef
choirModule_GetFunction (ChoirModuleRef module, const char* name, ChoirTypeRef type)
{
    if (module == nullptr) return nullptr;
    if (type == nullptr || type->kind != CHOIR_TYPE_FUNCTION) return nullptr;
    ChoirContextRef context = module->context;
    choirAssert(context != nullptr);
    ChoirString name2 = _choirContext_InternString(context, name);
    for (size_t i = 0; i < module->functions.count; i++) {
        ChoirFunctionRef function = module->functions.data[i];
        if (choirString_Equals(function->name, name2)) {
            // TODO(local): check that the types are equal and return nullptr (and report error when we do that) if not.
            return function;
        }
    }
    choirAssert(context->handle_arena != nullptr);
    ChoirFunctionRef function = choirArena_Alloc(context->handle_arena, sizeof(*function));
    ChoirValueRef value = _choirValue_Create(context, CHOIR_VALUE_FUNCTION);
    value->function = function;
    function->context = context;
    function->value = value;
    function->name = name2;
    function->type = type;
    function->return_count = type->function.return_count;
    size_t parameter_count = type->function.parameter_count;
    function->parameter_count = parameter_count;
    if (parameter_count > 0) {
        ChoirString* names = choirArena_Alloc(context->generic_arena, sizeof(*names) * parameter_count);
        ChoirValueRef* values = choirArena_Alloc(context->generic_arena, sizeof(*values) * parameter_count);
        for (size_t i = 0; i < parameter_count; i++) {
            ChoirString parameter_name = _choirContext_GetNextTempName(context, function);
            names[i] = parameter_name;
            ChoirValueRef parameter_value = _choirValue_Create(context, CHOIR_VALUE_FUNCTION_PARAM);
            parameter_value->function_parameter.function = function;
            parameter_value->function_parameter.parameter_index = i;
            values[i] = parameter_value;
        }
        function->parameter_names = names;
        function->parameter_values = values;
    }
    choirDa_Push(&module->functions, function);
    return function;
}
