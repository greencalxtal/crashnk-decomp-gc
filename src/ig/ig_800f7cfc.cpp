// ig unit .text 0x800F7CFC-0x800F7DE8: builds a temporary data list (0x34 bytes, one reference at
// +0x14), returns its word at lbl_802329D0->_390 and destroys it again.

#include "ig/ig_named_chain.h"

using namespace named_chain;

extern "C" char __vt__10igDataList[];
extern "C" char lbl_80205574[];
extern "C" char lbl_80205520[];
extern "C" char lbl_802159D0[];
extern "C" char lbl_8021597C[];

struct DataList : Base {
    DataList() { vt = __vt__10igDataList; }
};
struct List1 : DataList {
    List1() { vt = lbl_80205574; }
};
struct List2 : List1 {
    List2() { vt = lbl_80205520; }
};
struct List3 : List2 {
    List3() { vt = lbl_802159D0; }
};
struct Leaf : List3 {
    igU8 pad8[0x14 - 8];
    Ref f14;
    igU8 pad18[0x34 - 0x18];
    Leaf() {
        vt = lbl_8021597C;
        f14.p = 0;
    }
    ~Leaf() { vt = lbl_8021597C; }
};

extern "C" igU32 fn_800F7CFC() {
    Leaf* o = new Leaf;
    igU32 value = *(igU32*)((igU8*)o + lbl_802329D0->_390);
    delete o;
    return value;
}
