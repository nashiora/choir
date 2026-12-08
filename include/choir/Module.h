#ifndef CHOIR__MODULE_H_
#define CHOIR__MODULE_H_


#include "API.h"
#include "Opaque.h"

CHOIR_API ChoirModuleRef    choirModule_Create      (ChoirContextRef context, const char* name);
// CHOIR_API void              choirModule_Destroy     (ChoirModuleRef module);
CHOIR_API ChoirFunctionRef  choirModule_GetFunction (ChoirModuleRef module, const char* name, ChoirTypeRef type);


#endif /* CHOIR__MODULE_H_ */
