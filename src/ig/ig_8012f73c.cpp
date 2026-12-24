// ig unit (fn_8012F73C): builds a temporary 0x38-byte object, reads the default word
// at the context offset lbl_802329D0->_390 and destroys it again.
#include "ig/ig_named_chain.h"

using namespace named_chain;

extern "C" char lbl_8021CE40[];

struct Leaf : Upper<Str> {
    Ref f20;
    igU8 pad24[0x38 - 0x24];
    Leaf() {
        vt = lbl_8021CE40;
        f20.p = 0;
    }
    ~Leaf() { vt = lbl_8021CE40; }
};

extern "C" igU32 fn_8012F73C() {
    Leaf* o = new Leaf;
    igU32 value = *(igU32*)((igU8*)o + lbl_802329D0->_390);
    delete o;
    return value;
}
