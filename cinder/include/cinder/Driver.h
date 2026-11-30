#ifndef CINDER__DRIVER_H_
#define CINDER__DRIVER_H_


#include "API.h"
#include "Result.h"


CNDAPI_ATTR const char*  CNDAPI_CALL  cinderDriverVersionString   (CNDAPI_VOID);

CNDAPI_ATTR CinderResult CNDAPI_CALL  cinderDriver_CCompiler      (int argc, char** argv);
CNDAPI_ATTR CinderResult CNDAPI_CALL  cinderDriver_ModuleCompiler (int argc, char** argv);
CNDAPI_ATTR CinderResult CNDAPI_CALL  cinderDriver_BuildTool      (int argc, char** argv);


#endif /* CINDER__DRIVER_H_ */
