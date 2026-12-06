#ifndef CHOIR__API_H
#define CHOIR__API_H


#include <stdint.h>


#ifdef WIN32
#  define CHOIR_API
#else
#  define CHOIR_API
#endif

#define CHOIR_FALSE  (0)
#define CHOIR_TRUE   (!CHOIR_FALSE)

typedef int32_t ChoirBool;


#endif /* CHOIR__API_H */
