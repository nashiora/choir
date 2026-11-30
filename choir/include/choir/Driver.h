#ifndef CHOIR__DRIVER_H_
#define CHOIR__DRIVER_H_


#include "API.h"
#include "Result.h"


CHAPI_ATTR const char* CHAPI_CALL  choirDriverVersionString   (CHAPI_VOID);

CHAPI_ATTR ChoirResult CHAPI_CALL  choirDriver_SourceCompiler (int argc, char** argv);


#endif /* CHOIR__DRIVER_H_ */
