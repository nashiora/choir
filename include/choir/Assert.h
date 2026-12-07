#ifndef NDEBUG

#undef choirAssert
#undef choirAssertM
#undef choirAssertF

#define choirAssert(Condition)               ((Condition) ? (void) 0 : _choirAssert_Implementation(__FILE__, __LINE__, __func__, #Condition, "Assertion failed"))
#define choirAssertM(Condition, Message)     ((Condition) ? (void) 0 : _choirAssert_Implementation(__FILE__, __LINE__, __func__, #Condition, Message))
#define choirAssertF(Condition, Format, ...) ((Condition) ? (void) 0 : _choirAssert_Implementation(__FILE__, __LINE__, __func__, #Condition, "" Format "", __VA_ARGS__))

#endif


#ifndef CHOIR__ASSERT_H_
#define CHOIR__ASSERT_H_


#include "API.h"

CHOIR_API void  _choirAssert_Implementation (const char* file_name, int line_no, const char* function_name, const char* condition, const char* format, ...);


#endif /* CHOIR__ASSERT_H_ */
