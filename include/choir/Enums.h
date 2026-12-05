#ifndef CHOIR__ENUMS_H_
#define CHOIR__ENUMS_H_


typedef enum ChoirValueKind {
#define CHOIR_VALUE(Id)  CHOIR_VALUE_##Id,
#include "ValueKindX.h"
} ChoirValueKind;

typedef enum ChoirTypeKind {
#define CHOIR_TYPE(Id)  CHOIR_TYPE_##Id,
#include "TypeKindX.h"
} ChoirTypeKind;

typedef enum ChoirInstructionKind {
#define CHOIR_INST(Id)  CHOIR_INST_##Id,
#include "InstructionKindX.h"
} ChoirInstructionKind;


#endif /* CHOIR__ENUMS_H_ */
