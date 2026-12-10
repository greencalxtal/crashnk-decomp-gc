//@ reference: fn_1_232258
// destructor loop of an element vector: walks the elements backwards from
// data + count to data, calls the (empty, inline) element destructor, then
// clears the count (5 more copies).
#include "rel/twins.h"
struct ${name}_elem {
    u32 a;
    u32 b;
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
