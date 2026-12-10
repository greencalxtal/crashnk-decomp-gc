//@ reference: fn_1_2780B0
// clears a container of 0x18-byte elements: walks them backwards to run their
// (trivial) destructors and resets the count (1 more copy).
#include "rel/twins.h"

struct ${name}_element {
    u32 w[6];           // 0x18 bytes
};

struct ${name}_container {
    u32 f0;             // 0x00
    u32 count;          // 0x04
    ${name}_element* items;  // 0x08
};

extern "C" void ${name}(${name}_container* c) {
    ${name}_element* begin = c->items;
    ${name}_element* end = begin + c->count;
    for (${name}_element* p = end; p > begin; --p) {
        p[-1].~${name}_element();
    }
    c->count = 0;
}
