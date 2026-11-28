#ifndef CHOIR__SOURCE__INTERNAL_H_
#define CHOIR__SOURCE__INTERNAL_H_


#include <choir/API.h>
#include <choir/Source.h>
#include <choir/Support.h>

#include "../Support/DynamicArray.h"


struct ChoirSource {
    ChoirSourceManager* manager;
    ChoirString name;
    ChoirString text;
};


typedef struct ChoirSources {
    const ChoirAllocator* allocator;
    ChoirSource** data;
    size_t count, capacity;
} ChoirSources;

struct ChoirSourceManager {
    const ChoirAllocator* allocator;
    ChoirSources sources;
    ChoirArena* source_arena;
    ChoirArena* text_arena;
};


ChoirResult CHAPI_CALL _choirReadFileText(ChoirString* out_text, const char* file_path);


#endif /* CHOIR__SOURCE__INTERNAL_H_ */
