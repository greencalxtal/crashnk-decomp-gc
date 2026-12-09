// Engine unit .text 0x8001F89C..0x8001F8D4: discard an aggregate result
// (1 function). Retail name unknown; it keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).
//
// The callee returns igResult by value (hidden pointer in r3, this in r4,
// argument 0 in r5); the result is unused.

#include "ig/ig_object.h"

class SomeObj : public igObject {
public:
    virtual void v18(int);
    virtual igResult target(int); // vtable +0x54
};

extern "C" void fn_8001F89C(SomeObj* self) {
    igResult r = self->target(0);
}
