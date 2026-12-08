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
    return module;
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
    size_t parameter_count = type->function.parameter_count;
    if (parameter_count > 0) {
        ChoirValueRef* parameter_values = choirArena_Alloc(context->generic_arena, sizeof(*parameter_values) * parameter_count);
        for (size_t i = 0; i < parameter_count; i++) {
            ChoirValueRef parameter_value = _choirValue_Create(context, CHOIR_VALUE_FUNCTION_PARAM);
            parameter_value->function_parameter.function = function;
            parameter_value->function_parameter.parameter_index = i;
        }
        function->parameter_values = parameter_values;
        function->parameter_count = parameter_count;
    }
    return function;
}
