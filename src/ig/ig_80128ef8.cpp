// ig unit .text 0x80128EF8-0x80129074 (2 functions): forwards to fn_80136080 when the
// reference at +0x0C is set, and the default word of a temporary 0x14-byte named object.
// Flags: cflags_engine in configure.py (GC/2.7).
#include "ig/ig_named_chain.h"

using namespace named_chain;

extern "C" char lbl_8021BCE4[];
extern "C" igS32 fn_80136080(void* self, void* value);

struct Leaf : Named<Str> {
    Ref fC, f10;
    Leaf() {
        vt = lbl_8021BCE4;
        fC.p = 0;
        f10.p = 0;
    }
    ~Leaf() { vt = lbl_8021BCE4; }
};

extern "C" igS32 fn_80128EF8(Leaf* self, void* target) {
    igS32 result = 0;
    if (self->fC.p)
        result = fn_80136080(target, self->fC.p);
    return result;
}

extern "C" igU32 fn_80128F30() {
    Leaf* o = new Leaf;
    igU32 value = *(igU32*)((igU8*)o + lbl_802329D0->_390);
    delete o;
    return value;
}
