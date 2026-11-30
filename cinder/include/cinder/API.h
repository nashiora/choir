#ifndef CINDER__API_H_
#define CINDER__API_H_


#if defined(_WIN32)
#  if defined(CINDER_DYNAMIC)
#    if defined(CINDER_EXPORTS)
#      define CNDAPI_ATTR  __declspec(dllexport)
#    else
#      define CNDAPI_ATTR  __declspec(dllimport)
#    endif
#  else
#    define CNDAPI_ATTR
#  endif
#  define CNDAPI_CALL  __stdcall
#  define CNDAPI_FUNC  __stdcall
#else
#  define CNDAPI_ATTR
#  define CNDAPI_CALL
#  define CNDAPI_FUNC
#endif

#if (defined(__STDC_VERSION__) && (__STDC_VERSION__ - 0) > 202000L) || defined(__cplusplus)
#  define CNDAPI_VOID
#else
#  define CNDAPI_VOID  void
#endif


#endif /* CINDER__API_H_ */
