// ig unit .text 0x801288BC-0x801289E8 (fn_801288BC): builds a temporary 0x1C-byte named
// object with one counted reference, reads the default word at the context offset
// lbl_802329D0->_390 and destroys it again.
#include "ig/ig_named_chain.h"

using namespace named_chain;

extern "C" char lbl_8021BB08[];
extern "C" char lbl_8021B850[];

struct Parent : Named<Str> {
    igU8 _0C[4];
    Parent() { vt = lbl_8021BB08; }
    ~Parent() { vt = lbl_8021BB08; }
};

struct Leaf : Parent {
    Ref f10;
    igU8 _14[8];
    Leaf() {
        vt = lbl_8021B850;
        f10.p = 0;
    }
    ~Leaf() { vt = lbl_8021B850; }
};

extern "C" igU32 fn_801288BC() {
    Leaf* o = new Leaf;
    igU32 value = *(igU32*)((igU8*)o + lbl_802329D0->_390);
    delete o;
    return value;
}
