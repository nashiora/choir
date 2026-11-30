#ifndef CINDER__CORE_H_
#define CINDER__CORE_H_


#include <choir/Core.h>
#include <choir/Support.h>
#include <choir/Source.h>

#include "API.h"
#include "AST.h"


typedef uint64_t CinderId;

typedef struct CinderTranslationUnit CinderTranslationUnit;


CHAPI_ATTR const char*             CHAPI_CALL   cinderLibraryVersionString           (CNDAPI_VOID);

CNDAPI_ATTR CinderTranslationUnit* CNDAPI_CALL  cinderTranslationUnit_Create         (const ChoirAllocator* allocator);
CNDAPI_ATTR void                   CNDAPI_CALL  cinderTranslationUnit_Destroy        (CinderTranslationUnit* unit);
CNDAPI_ATTR ChoirDiagnostics*      CNDAPI_CALL  cinderTranslationUnit_GetDiagnostics (CinderTranslationUnit* unit);

/* and all the 'wrapper' diagnostic calls can go down here at the bottom. */

CNDAPI_ATTR void CNDAPI_CALL  cinderDiag_UnfinishedBlockComment (CinderTranslationUnit* unit, ChoirLocation loc, uint32_t nesting);


#endif /* CINDER__CORE_H_ */
