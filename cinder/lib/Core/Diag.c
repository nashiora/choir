#include <inttypes.h>

#include <choir/Core.h>

#include "Internal.h"


CNDAPI_ATTR void CNDAPI_CALL
cinderDiag_UnfinishedBlockComment (CinderTranslationUnit* unit, ChoirLocation loc, uint32_t nesting)
{
    choirDiag_Issue(unit->diags, CHOIR_DIAG_ERROR, loc, "unfinished block comment (%" PRIu32 " unclosed block openings)", nesting);
}
