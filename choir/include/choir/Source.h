#ifndef CHOIR__SOURCE_H_
#define CHOIR__SOURCE_H_


#include <stdint.h>

#include "API.h"
#include "Result.h"
#include "Support.h"


typedef struct ChoirSource        ChoirSource;
typedef struct ChoirSourceManager ChoirSourceManager;


typedef struct ChoirLocation {
    const ChoirSource* source;
    size_t offset;
    size_t length;
} ChoirLocation;

typedef struct ChoirLocationInfo {
    const ChoirSource* source;
    size_t offset;
    size_t length;
    uint64_t line;
    uint64_t column;
    ChoirString line_text;
} ChoirLocationInfo;


CHAPI_ATTR ChoirResult         CHAPI_CALL  choirSourceManager_Create            (const ChoirAllocator* allocator, ChoirSourceManager** out_manager);
CHAPI_ATTR void                CHAPI_CALL  choirSourceManager_Destroy           (ChoirSourceManager* manager);
CHAPI_ATTR ChoirResult         CHAPI_CALL  choirSourceManager_GetSource         (ChoirSourceManager* manager, const char* name, const char* text, ChoirSource** out_source);
CHAPI_ATTR ChoirResult         CHAPI_CALL  choirSourceManager_GetSourceFromFile (ChoirSourceManager* manager, const char* file_path, ChoirSource** out_source);

// CHAPI_ATTR ChoirSource*        CHAPI_CALL  choirSource_Create                   (const ChoirAllocator* allocator, const char* name, const char* text);
// CHAPI_ATTR ChoirSource*        CHAPI_CALL  choirSource_CreateFromFile           (const ChoirAllocator* allocator, const char* file_path);
// CHAPI_ATTR void                CHAPI_CALL  choirSource_Destroy                  (ChoirSource* source);
CHAPI_ATTR ChoirString         CHAPI_CALL  choirSource_GetName                  (const ChoirSource* source);
CHAPI_ATTR ChoirString         CHAPI_CALL  choirSource_GetText                  (const ChoirSource* source);

CHAPI_ATTR ChoirString         CHAPI_CALL  choirLocation_GetSpelling            (ChoirLocation location);
CHAPI_ATTR ChoirLocationInfo   CHAPI_CALL  choirLocation_SeekInfo               (ChoirLocation location);


#endif /* CHOIR__SOURCE_H_ */
