#include <choir/API.h>
#include <choir/Core.h>

#include "Version.h"


CHAPI_ATTR const char* CHAPI_CALL
choirVersionString (CHAPI_VOID)
{
    return CHOIR_VERSION;
}
