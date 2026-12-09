#ifndef CHOIR__BUILDER_H_
#define CHOIR__BUILDER_H_


#include "API.h"
#include "Enums.h"
#include "Opaque.h"

CHOIR_API ChoirBuilderRef      choirBuilder_Create               (ChoirContextRef context);
CHOIR_API void                 choirBuilder_Destroy              (ChoirBuilderRef builder);
CHOIR_API ChoirFunctionRef     choirBuilder_GetInsertFunction    (ChoirBuilderRef builder);
CHOIR_API ChoirBlockRef        choirBuilder_GetInsertBlock       (ChoirBuilderRef builder);
CHOIR_API ChoirInstructionRef  choirBuilder_GetInsertInstruction (ChoirBuilderRef builder);
CHOIR_API void                 choirBuilder_PositionAtStart      (ChoirBuilderRef builder, ChoirBlockRef block);
CHOIR_API void                 choirBuilder_PositionAtEnd        (ChoirBuilderRef builder, ChoirBlockRef block);
CHOIR_API void                 choirBuilder_PositionBefore       (ChoirBuilderRef builder, ChoirInstructionRef instruction);
CHOIR_API void                 choirBuilder_PositionAtAfter      (ChoirBuilderRef builder, ChoirInstructionRef instruction);

CHOIR_API ChoirInstructionRef  choirBuildReturnVoid (ChoirBuilderRef builder);
CHOIR_API ChoirInstructionRef  choirBuildReturn1    (ChoirBuilderRef builder, ChoirValueRef value);
CHOIR_API ChoirInstructionRef  choirBuildReturn     (ChoirBuilderRef builder, ChoirValueRef* values, size_t value_count);


#endif /* CHOIR__BUILDER_H_ */
