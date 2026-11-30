#ifndef CINDER__FRONT_END_H_
#define CINDER__FRONT_END_H_


#include <choir/Source.h>
#include <choir/Support.h>

#include "API.h"
#include "Core.h"


CNDAPI_ATTR CinderToken*    CNDAPI_CALL  cinderTokenizeSource              (CinderTranslationUnit* unit, const ChoirSource* source);


#endif /* CINDER__FRONT_END_H_ */
