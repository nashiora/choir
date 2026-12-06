#ifndef CHOIR__MEMORY_BUFFER_H_
#define CHOIR__MEMORY_BUFFER_H_


#include <stddef.h>

#include "API.h"
#include "Enums.h"
#include "Opaque.h"


CHOIR_API ChoirMemoryBufferRef  choirMemoryBuffer_Create                 (void* data, size_t count);
CHOIR_API ChoirMemoryBufferRef  choirMemoryBuffer_CreateFromFileContents (const char* file_path);
CHOIR_API void                  choirMemoryBuffer_Destroy                (ChoirMemoryBufferRef buffer);


#endif /* CHOIR__MEMORY_BUFFER_H_ */
