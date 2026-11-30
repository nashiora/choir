#include <cinder/API.h>
#include <cinder/Core.h>

#include "../../src/version.h"


CHAPI_ATTR const char* CHAPI_CALL
cinderLibraryVersionString (CNDAPI_VOID)
{
    return CINDER_LIBRARY_VERSION;
}
