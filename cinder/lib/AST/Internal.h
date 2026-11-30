#ifndef CINDER__AST__INTERNAL_H_
#define CINDER__AST__INTERNAL_H_


#include <cinder/AST.h>


struct CinderToken {
    CinderToken* next;
    CinderTokenKind kind;
    ChoirLocation location;
    union {
        uint64_t const_integer;
        double const_floating;
        ChoirString const_string;
        uint32_t const_char;
    };
};


#endif /* CINDER__AST__INTERNAL_H_ */
