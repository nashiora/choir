#ifndef CINDER__DRIVER__INTERNAL_H_
#define CINDER__DRIVER__INTERNAL_H_


#include <choir/Support.h>

#include <cinder/API.h>
#include <cinder/Driver.h>
#include <cinder/Result.h>


#define SHIFT()  (argc <= 0 ? CHOIR_STR_EMPTY : (argc--, choirString(*argv++)))


typedef struct CinderDriverCCompilerArgs {
    ChoirString invoked_as;
} CinderDriverCCompilerArgs;

typedef struct CinderDriverModuleCompilerArgs {
    ChoirString invoked_as;
} CinderDriverModuleCompilerArgs;

typedef struct CinderDriverBuildToolArgs {
    ChoirString invoked_as;
} CinderDriverBuildToolArgs;


CNDAPI_ATTR CinderResult CNDAPI_CALL  _cinderDriver_CCompiler      (const CinderDriverCCompilerArgs* args);
CNDAPI_ATTR CinderResult CNDAPI_CALL  _cinderDriver_ModuleCompiler (const CinderDriverModuleCompilerArgs* args);
CNDAPI_ATTR CinderResult CNDAPI_CALL  _cinderDriver_BuildTool      (const CinderDriverBuildToolArgs* args);


#endif /* CINDER__DRIVER__INTERNAL_H_ */
