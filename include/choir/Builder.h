#ifndef CHOIR__BUILDER_H_
#define CHOIR__BUILDER_H_


#include "API.h"
#include "Enums.h"
#include "Opaque.h"


CHOIR_API ChoirBuilderRef  choirBuilder_Create  (ChoirContextRef context);
CHOIR_API void             choirBuilder_Destroy (ChoirBuilderRef builder);


#endif /* CHOIR__BUILDER_H_ */
