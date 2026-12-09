#ifndef CHOIR__CONSTANT_H_
#define CHOIR__CONSTANT_H_


#include "API.h"
#include "Enums.h"
#include "Opaque.h"

CHOIR_API ChoirValueRef         choirConstantInteger               (ChoirContextRef context, ChoirTypeRef type, uint64_t value);
CHOIR_API ChoirValueRef         choirConstantFloating              (ChoirContextRef context, ChoirTypeRef type, double value);
CHOIR_API ChoirValueRef         choirConstantBuffer                (ChoirContextRef context, ChoirMemoryBufferRef value);
CHOIR_API ChoirValueRef         choirConstantArray                 (ChoirContextRef context, ChoirTypeRef type, const ChoirValueRef* elements);

CHOIR_API ChoirConstantKind     choirConstant_GetKind              (ChoirConstantRef constant);
CHOIR_API ChoirTypeRef          choirConstant_GetType              (ChoirConstantRef constant);
CHOIR_API uint64_t              choirConstant_GetIntegerValue      (ChoirConstantRef constant);
CHOIR_API double                choirConstant_GetFloatingValue     (ChoirConstantRef constant);
CHOIR_API ChoirMemoryBufferRef  choirConstant_GetBuffer            (ChoirConstantRef constant);
CHOIR_API const ChoirValueRef*  choirConstant_GetArrayElements     (ChoirConstantRef constant);
CHOIR_API ChoirValueRef         choirConstant_GetArrayElementAt    (ChoirConstantRef constant, size_t element_index);
CHOIR_API size_t                choirConstant_GetArrayElementCount (ChoirConstantRef constant);


#endif /* CHOIR__CONSTANT_H_ */
