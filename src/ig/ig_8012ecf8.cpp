// ig unit (fn_8012ECF8): builds a temporary 0x50-byte object with three counted references,
// reads the default word at the context offset lbl_802329D0->_390 and destroys it again.
#include "global.h"
#include "ig/ig_named_chain.h"

using namespace named_chain;

extern "C" char lbl_8021B588[];
extern "C" char lbl_8021CAB0[];

struct Parent : Base {
    Parent() { vt = lbl_8021B588; }
};

struct Leaf : Parent {
    u8 pad8[0x18 - 8];
    Ref f18, f1C;
    u8 pad20[4];
    Ref f24;
    u8 pad28[0x50 - 0x28];
    Leaf() {
        vt = lbl_8021CAB0;
        f18.p = 0;
        f1C.p = 0;
        f24.p = 0;
    }
    ~Leaf() { vt = lbl_8021CAB0; }
};

extern "C" u32 fn_8012ECF8() {
    Leaf* o = new Leaf;
    u32 value = *(u32*)((u8*)o + lbl_802329D0->_390);
    delete o;
    return value;
}
