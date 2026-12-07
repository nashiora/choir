#ifndef CHOIR__ALIGN_H_
#define CHOIR__ALIGN_H_


#include "API.h"

CHOIR_API size_t  choirAlign_EnsurePowerOfTwo    (size_t alignment);
CHOIR_API size_t  choirAlign_GetAlignmentPadding (size_t value, size_t alignment);
CHOIR_API size_t  choirAlign                     (size_t value, size_t alignment);


#endif /* CHOIR__ALIGN_H_ */
