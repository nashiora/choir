#ifndef CHOIR__CORE__INTERNAL_H_
#define CHOIR__CORE__INTERNAL_H_


#include <choir/API.h>
#include <choir/Core.h>
#include <choir/Support.h>


struct ChoirDiagnostics {
    const ChoirAllocator* allocator;
    ChoirBool diag_use_color;
    ChoirDiagnosticLocationFormat diag_loc_format;
};


typedef struct ChoirModules {
    const ChoirAllocator* allocator;
    ChoirModule** data;
    size_t count, capacity;
} ChoirModules;

struct ChoirContext {
    const ChoirAllocator* allocator;
    ChoirArena* string_arena;
    ChoirArena* handle_arena;
    ChoirModules modules;
    ChoirType* type_void;
    ChoirType* type_int_common[4];
};


struct ChoirModule {
    ChoirContext* context;
    ChoirString name;
};


struct ChoirType {
    ChoirTypeKind kind;
    uint32_t bit_width;
};


void       CHAPI_CALL  _choirModule_Deinit (ChoirModule* module);

ChoirType* CHAPI_CALL  _choirType_Create   (ChoirContext* context, ChoirTypeKind kind);
void       CHAPI_CALL  _choirType_Deinit   (ChoirType* type);


#endif /* CHOIR__CORE__INTERNAL_H_ */
