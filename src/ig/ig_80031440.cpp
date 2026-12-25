// ig unit .text 0x80031440-0x8003154C: the default-value slot of a temporary
// 0x64-byte object.
// Flags: cflags_engine in configure.py (GC/2.7).
#include "ig/ig_named_chain.h"

using namespace named_chain;

extern "C" char lbl_801FB074[];
extern "C" char lbl_801F45EC[];

struct Obj31440Base : Base {
    Str s08;
    Ref r0C;
    Obj31440Base() {
        vt = lbl_801FB074;
        s08.p = 0;
        r0C.p = 0;
    }
    ~Obj31440Base() { vt = lbl_801FB074; }
};

struct Obj31440 : Obj31440Base {
    igU8 _10[0x54];
    Obj31440() { vt = lbl_801F45EC; }
    ~Obj31440() { vt = lbl_801F45EC; }
};

extern "C" igU32 fn_80031440() {
    Obj31440* o = new Obj31440;
    igU32 value = *(igU32*)((igU8*)o + lbl_802329D0->_390);
    delete o;
    return value;
}
