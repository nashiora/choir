#include <choir/Align.h>

#include "Internal.h"

CHOIR_API size_t
choirAlign_EnsurePowerOfTwo (size_t alignment)
{
    alignment--;
    alignment |= alignment >> 1;
    alignment |= alignment >> 2;
    alignment |= alignment >> 4;
    alignment |= alignment >> 8;
    alignment |= alignment >> 16;
    alignment |= alignment >> 32;
    return alignment + 1;
}

CHOIR_API size_t
choirAlign_GetAlignmentPadding (size_t value, size_t alignment)
{
    return (alignment - (value % alignment)) % alignment;
}

CHOIR_API size_t
choirAlign (size_t value, size_t alignment)
{
    return value + choirAlign_GetAlignmentPadding(value, alignment);
}
