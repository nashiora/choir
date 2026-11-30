#include <choir/API.h>
#include <choir/Core.h>

#include "../../src/version.h"


CHAPI_ATTR const char* CHAPI_CALL
choirDriverVersionString (CHAPI_VOID)
{
    return CHOIR_DRIVER_VERSION;
}
