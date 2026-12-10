//@ reference: fn_1_23C424
// clears a container of 6-byte elements: walks them backwards to run their
// (trivial) destructors and resets the count (1 more copy).
#include "rel/twins.h"

struct ${name}_element6 {
    u8 b[6];            // 6 bytes
};

struct ${name}_container6 {
    u32 f0;             // 0x00
    u32 count;          // 0x04
    ${name}_element6* items;  // 0x08
};

extern "C" void ${name}(${name}_container6* c) {
    ${name}_element6* begin = c->items;
    ${name}_element6* end = begin + c->count;
    for (${name}_element6* p = end; p > begin; --p) {
        p[-1].~${name}_element6();
    }
    c->count = 0;
}
