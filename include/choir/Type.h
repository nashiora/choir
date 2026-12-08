#ifndef CHOIR__TYPE_H_
#define CHOIR__TYPE_H_


#include "API.h"
#include "Enums.h"
#include "Opaque.h"

CHOIR_API ChoirTypeKind  choirType_GetKind (ChoirTypeRef type);
CHOIR_API ChoirBool      choirType_Equals  (ChoirTypeRef a, ChoirTypeRef b);

CHOIR_API ChoirTypeRef   choirTypeVoid     (ChoirContextRef context);
CHOIR_API ChoirTypeRef   choirTypePointer  (ChoirContextRef context);
CHOIR_API ChoirTypeRef   choirTypeInteger  (ChoirContextRef context, uint16_t bit_width);
CHOIR_API ChoirTypeRef   choirTypeSingle   (ChoirContextRef context);
CHOIR_API ChoirTypeRef   choirTypeDouble   (ChoirContextRef context);
CHOIR_API ChoirTypeRef   choirTypeFunction (ChoirContextRef context, ChoirTypeRef* return_types, size_t return_count, ChoirTypeRef* parameter_types, size_t parameter_count);
CHOIR_API ChoirTypeRef   choirTypeStruct   (ChoirContextRef context, ChoirTypeRef* field_types, size_t field_count);
CHOIR_API ChoirTypeRef   choirTypeArray    (ChoirContextRef context, ChoirTypeRef element_type, size_t element_count);


#endif /* CHOIR__TYPE_H_ */
