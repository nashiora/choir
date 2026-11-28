#ifndef CHOIR__API_H_
#define CHOIR__API_H_


#if defined(_WIN32)
#  if defined(CHOIR_DYNAMIC)
#    if defined(CHOIR_EXPORTS)
#      define CHAPI_ATTR  __declspec(dllexport)
#    else
#      define CHAPI_ATTR  __declspec(dllimport)
#    endif
#  else
#    define CHAPI_ATTR
#  endif
#  define CHAPI_CALL  __stdcall
#  define CHAPI_FUNC  __stdcall
#else
#  define CHAPI_ATTR
#  define CHAPI_CALL
#  define CHAPI_FUNC
#endif

#if (defined(__STDC_VERSION__) && (__STDC_VERSION__ - 0) > 202000L) || defined(__cplusplus)
#  define CHAPI_VOID
#else
#  define CHAPI_VOID  void
#endif


#endif /* CHOIR__API_H_ */
