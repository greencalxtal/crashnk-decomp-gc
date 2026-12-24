// ig unit .text 0x800F5B10-0x800F5CFC: builds a temporary 0x28-byte object, reads the default word at
// the context offset lbl_802329D0->_390 and destroys it again.

#include "ig/ig_named_chain.h"

using namespace named_chain;

extern "C" char lbl_802155B8[];

struct Leaf : Upper<Str> {
    Ref f20;
    igU8 pad24[0x28 - 0x24];
    Leaf() {
        vt = lbl_802155B8;
        f20.p = 0;
    }
    ~Leaf() { vt = lbl_802155B8; }
};

extern "C" igU32 fn_800F5B10() {
    Leaf* o = new Leaf;
    igU32 value = *(igU32*)((igU8*)o + lbl_802329D0->_390);
    delete o;
    return value;
}
