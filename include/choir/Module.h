#ifndef CHOIR__MODULE_H_
#define CHOIR__MODULE_H_


#include "API.h"
#include "Opaque.h"

#include "String.h"

CHOIR_API ChoirModuleRef    choirModule_Create      (ChoirContextRef context, const char* name);
// CHOIR_API void              choirModule_Destroy     (ChoirModuleRef module);
CHOIR_API ChoirFunctionRef  choirModule_GetFunction (ChoirModuleRef module, const char* name, ChoirTypeRef type);
CHOIR_API size_t            choirModule_PrintInto   (ChoirModuleRef module, ChoirDString* dstring, bool use_ansi_color);
CHOIR_API void              choirModule_Dump        (ChoirModuleRef module, bool use_ansi_color);


#endif /* CHOIR__MODULE_H_ */
