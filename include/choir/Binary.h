#ifndef CHOIR_BINARY_H_
#define CHOIR_BINARY_H_


#include "API.h"
#include "Enums.h"
#include "Opaque.h"


CHOIR_API ChoirBinaryRef  choirBinary_Create  (ChoirMemoryBufferRef buffer);
CHOIR_API void            choirBinary_Destroy (ChoirBinaryRef binary);
CHOIR_API ChoirBinaryKind choirBinary_GetKind (ChoirBinaryRef binary);

CHOIR_API ChoirObjectSectionIteratorRef  choirBinary_GetObjectSectionIterator      (ChoirBinaryRef binary);
CHOIR_API ChoirBool                      choirBinary_IsObjectSectionIteratorAtEnd  (ChoirBinaryRef binary, ChoirObjectSectionIteratorRef iterator);
CHOIR_API void                           choirObjectSectionIterator_MoveToNext     (ChoirObjectSectionIteratorRef iterator);
CHOIR_API const char*                    choirObjectSectionIterator_GetSectionName (ChoirObjectSectionIteratorRef iterator);
CHOIR_API uint64_t                       choirObjectSectionIterator_GetSectionSize (ChoirObjectSectionIteratorRef iterator);

CHOIR_API ChoirArchiveChildIteratorRef   choirBinary_GetArchiveChildIterator       (ChoirBinaryRef binary);
CHOIR_API ChoirBool                      choirBinary_IsArchiveChildIteratorAtEnd   (ChoirBinaryRef binary, ChoirArchiveChildIteratorRef iterator);
CHOIR_API void                           choirArchiveChildIterator_MoveToNext      (ChoirArchiveChildIteratorRef iterator);
CHOIR_API const char*                    choirArchiveChildIterator_GetChildName    (ChoirArchiveChildIteratorRef iterator);


#endif /* CHOIR_BINARY_H_ */
