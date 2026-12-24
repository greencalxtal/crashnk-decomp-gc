// ig unit .text 0x800F9A7C-0x800F9C68: builds a temporary 0x40-byte object, reads the default word at
// the context offset lbl_802329D0->_390 and destroys it again.

#include "ig/ig_named_chain.h"

using namespace named_chain;

extern "C" char lbl_80215F84[];

struct Leaf : Upper<Str> {
    igU8 pad20[0x3C - 0x20];
    Ref f3C;
    Leaf() {
        vt = lbl_80215F84;
        f3C.p = 0;
    }
    ~Leaf() { vt = lbl_80215F84; }
};

extern "C" igU32 fn_800F9A7C() {
    Leaf* o = new Leaf;
    igU32 value = *(igU32*)((igU8*)o + lbl_802329D0->_390);
    delete o;
    return value;
}
