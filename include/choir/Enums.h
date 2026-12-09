#ifndef CHOIR__ENUMS_H_
#define CHOIR__ENUMS_H_


typedef enum ChoirValueKind {
#define CHOIR_VALUE(Id)  CHOIR_VALUE_##Id,
#include "ValueKindX.h"
} ChoirValueKind;

typedef enum ChoirConstantKind {
#define CHOIR_CONSTANT(Id)  CHOIR_CONSTANT_##Id,
#include "ConstantKindX.h"
} ChoirConstantKind;

typedef enum ChoirTypeKind {
#define CHOIR_TYPE(Id)  CHOIR_TYPE_##Id,
#include "TypeKindX.h"
} ChoirTypeKind;

typedef enum ChoirInstructionKind {
#define CHOIR_INST(Id)  CHOIR_INST_##Id,
#include "InstructionKindX.h"
} ChoirInstructionKind;

typedef enum ChoirBinaryKind {
    CHOIR_BINARY_UNKNOWN,
    CHOIR_BINARY_ARCHIVE,
    CHOIR_BINARY_IR,
    CHOIR_BINARY_COFF,
    CHOIR_BINARY_COFF_IMPORT_FILE,
    CHOIR_BINARY_ELF32L,
    CHOIR_BINARY_ELF32B,
    CHOIR_BINARY_ELF64L,
    CHOIR_BINARY_ELF64B,
} ChoirBinaryKind;


#endif /* CHOIR__ENUMS_H_ */
