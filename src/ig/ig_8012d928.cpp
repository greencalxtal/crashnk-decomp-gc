// ig unit (fn_8012D928): builds a temporary 0xC-byte named object, reads the default word
// at the context offset lbl_802329D0->_390 and destroys it again.
#include "ig/ig_named_chain.h"

using namespace named_chain;

extern "C" char lbl_8021C7E8[];
extern "C" char lbl_8021C798[];

struct Parent : Base {
    Parent() { vt = lbl_8021C7E8; }
};

struct Leaf : Parent {
    Str name;
    Leaf() {
        vt = lbl_8021C798;
        name.p = 0;
    }
    ~Leaf() { vt = lbl_8021C798; }
};

extern "C" igU32 fn_8012D928() {
    Leaf* o = new Leaf;
    igU32 value = *(igU32*)((igU8*)o + lbl_802329D0->_390);
    delete o;
    return value;
}
