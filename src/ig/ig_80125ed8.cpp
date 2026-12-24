// ig unit .text 0x80125ED8-0x8012601C (fn_80125ED8): builds a temporary 0x18-byte named
// object with two counted references, reads the default word at the context offset
// lbl_802329D0->_390 and destroys it again.
#include "ig/ig_named_chain.h"

using namespace named_chain;

extern "C" char lbl_8021B210[];

struct Leaf : Named<Str> {
    Ref fC, f10;
    igU8 _14[4];
    Leaf() {
        vt = lbl_8021B210;
        fC.p = 0;
        f10.p = 0;
    }
    ~Leaf() { vt = lbl_8021B210; }
};

extern "C" igU32 fn_80125ED8() {
    Leaf* o = new Leaf;
    igU32 value = *(igU32*)((igU8*)o + lbl_802329D0->_390);
    delete o;
    return value;
}
