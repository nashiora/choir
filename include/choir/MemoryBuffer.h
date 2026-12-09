#ifndef CHOIR__MEMORY_BUFFER_H_
#define CHOIR__MEMORY_BUFFER_H_


#include "API.h"
#include "Enums.h"
#include "Opaque.h"


CHOIR_API ChoirMemoryBufferRef  choirMemoryBuffer_Create              (ChoirAllocatorRef allocator);
CHOIR_API void                  choirMemoryBuffer_Destroy             (ChoirMemoryBufferRef buffer);
CHOIR_API ChoirBool             choirMemoryBuffer_SetFromUserData     (ChoirMemoryBufferRef buffer, const void* data, size_t size, ChoirBool assume_ownership);
CHOIR_API ChoirBool             choirMemoryBuffer_SetFromFileContents (ChoirMemoryBufferRef buffer, const char* file_path);
CHOIR_API const void*           choirMemoryBuffer_GetData             (ChoirMemoryBufferRef buffer);
CHOIR_API size_t                choirMemoryBuffer_GetSize             (ChoirMemoryBufferRef buffer);


#endif /* CHOIR__MEMORY_BUFFER_H_ */
