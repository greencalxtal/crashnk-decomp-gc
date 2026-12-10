//@ reference: fn_1_24447C
// destructor loop of a 16-byte element vector: walks the elements backwards
// from data + count to data, calls the (empty, inline) element destructor,
// then clears the count (1 more copy).
#include "rel/twins.h"
struct ${name}_elem {
    u32 a;
    u32 b;
    u32 c;
    u32 d;
    ~${name}_elem() {}
};
struct ${name}_vec {
    u32 f0;
    u32 count;
    ${name}_elem* data;
};
extern "C" void ${name}(${name}_vec* v) {
    for (${name}_elem* p = v->data + v->count; p > v->data; ) {
        p--;
        p->~${name}_elem();
    }
    v->count = 0;
}
