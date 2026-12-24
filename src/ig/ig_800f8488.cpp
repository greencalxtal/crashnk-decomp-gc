// ig unit .text 0x800F8488-0x800F86F0: destructor of the holder of fn_800F83EC.

#include "ig/ig_named_chain.h"

extern "C" char lbl_802157E0[];
struct Holder800F8488 {
    void* vt;
    char _04[0x10 - 4];
    named_chain::Ref f10;
    named_chain::Ref f14;
    named_chain::Ref f18;
    named_chain::Ref f1C;
    named_chain::Ref f20;
    named_chain::Ref f24;
    named_chain::Ref f28;
    named_chain::Ref f2C;
    char _30[0x34 - 0x30];
    named_chain::Ref f34;
    named_chain::Ref f38;
    char _3C[0x40 - 0x3C];
    named_chain::Ref f40;
    };

/* Frees the holder when flag > 0. */
extern "C" void* fn_800F8488(void* self, igS16 flag) {
    Holder800F8488* obj = (Holder800F8488*)self;
    if (obj) {
        obj->vt = lbl_802157E0;
        obj->f40.~Ref();
        obj->f38.~Ref();
        obj->f34.~Ref();
        obj->f2C.~Ref();
        obj->f28.~Ref();
        obj->f24.~Ref();
        obj->f20.~Ref();
        obj->f1C.~Ref();
        obj->f18.~Ref();
        obj->f14.~Ref();
        obj->f10.~Ref();
        if (flag > 0)
            __dl__8igObjectFPv(obj);
    }
    return self;
}
