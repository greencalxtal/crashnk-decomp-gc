// ig unit .text 0x801258F0-0x80125A48 (fn_801258F0): builds a temporary 0x18-byte object
// with four counted references, reads the default word at the context offset
// lbl_802329D0->_390 and destroys it again.
#include "ig/ig_named_chain.h"

using namespace named_chain;

extern "C" char lbl_8021B118[];

struct Leaf : Base {
    Ref f8, fC, f10, f14;
    Leaf() {
        vt = lbl_8021B118;
        f8.p = 0;
        fC.p = 0;
        f10.p = 0;
        f14.p = 0;
    }
    ~Leaf() { vt = lbl_8021B118; }
};

extern "C" igU32 fn_801258F0() {
    Leaf* o = new Leaf;
    igU32 value = *(igU32*)((igU8*)o + lbl_802329D0->_390);
    delete o;
    return value;
}
