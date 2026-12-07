#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>

#include <choir/Assert.h>

CHOIR_API void
_choirAssert_Implementation (const char* file_name, int line_no, const char* function_name, const char* condition, const char* format, ...)
{
    fprintf(stderr, "%s:%d: In function %s: ", file_name, line_no, function_name);
    va_list v;
    va_start(v, format);
    vfprintf(stderr, format, v);
    va_end(v);
    fprintf(stderr, "\n  Failed condition: %s\n", condition);
    fflush(stderr);
    // abort();
    exit(1);
}
