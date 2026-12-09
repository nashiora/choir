#ifndef CHOIR__VALUE_H_
#define CHOIR__VALUE_H_


#include "API.h"
#include "Enums.h"
#include "Opaque.h"

#include "String.h"

CHOIR_API ChoirValueKind       choirValue_GetKind               (ChoirValueRef value);
CHOIR_API ChoirTypeRef         choirValue_GetType               (ChoirValueRef value);
CHOIR_API ChoirString          choirValue_GetName               (ChoirValueRef value);

CHOIR_API ChoirValueRef        choirValue_FromGlobal            (ChoirGlobalRef global);
CHOIR_API ChoirValueRef        choirValue_FromFunction          (ChoirFunctionRef function);
CHOIR_API ChoirValueRef        choirValue_FromFunctionParameter (ChoirFunctionRef function, size_t parameter_index);
CHOIR_API ChoirValueRef        choirValue_FromBlock             (ChoirBlockRef block);
CHOIR_API ChoirValueRef        choirValue_FromBlockParameter    (ChoirBlockRef block, size_t parameter_index);
CHOIR_API ChoirValueRef        choirValue_FromResult            (ChoirInstructionRef instruction, size_t result_index);

CHOIR_API ChoirGlobalRef       choirValue_GetGlobal             (ChoirValueRef value);
CHOIR_API ChoirFunctionRef     choirValue_GetFunction           (ChoirValueRef value);
CHOIR_API ChoirTypeRef         choirValue_GetFunctionParamType  (ChoirValueRef value);
CHOIR_API ChoirString          choirValue_GetFunctionParamName  (ChoirValueRef value);
CHOIR_API size_t               choirValue_GetFunctionParamIndex (ChoirValueRef value);
CHOIR_API ChoirBlockRef        choirValue_GetBlock              (ChoirValueRef value);
CHOIR_API ChoirTypeRef         choirValue_GetBlockParamType     (ChoirValueRef value);
CHOIR_API ChoirString          choirValue_GetBlockParamName     (ChoirValueRef value);
CHOIR_API size_t               choirValue_GetBlockParamIndex    (ChoirValueRef value);
CHOIR_API ChoirInstructionRef  choirValue_GetResultInstruction  (ChoirValueRef value);
CHOIR_API ChoirTypeRef         choirValue_GetResultType         (ChoirValueRef value);
CHOIR_API ChoirString          choirValue_GetResultName        (ChoirValueRef value);
CHOIR_API size_t               choirValue_GetResultIndex        (ChoirValueRef value);


#endif /* CHOIR__VALUE_H_ */
