#ifndef CHOIR__CONTEXT_H_
#define CHOIR__CONTEXT_H_


#include "API.h"
#include "Enums.h"
#include "Opaque.h"

CHOIR_API ChoirContextRef  choirContext_Create  (ChoirAllocatorRef allocator);
CHOIR_API void             choirContext_Destroy (ChoirContextRef context);


#endif /* CHOIR__CONTEXT_H_ */
