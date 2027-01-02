// ig unit .text 0x8004F6A8-0x8004F728: releases the two globals lbl_802334EC and lbl_802334F0 through fn_8004F7CC,
// clears them, then calls the 0x140 slot of pool.
#include "ig/ig_object.h"
#include "ig/ig_vtable_header.h"

#define VFN(p, off) (*(void**)(*(igU8**)(p) + (off)))

extern "C" void* lbl_802334EC;
extern "C" void* lbl_802334F0;
extern "C" void* fn_8004F7CC(void* p, igS16 flags);

// Vtable view: 78 dummy slots, so the slot sits at vtable offset 0x140.
struct VtView78 {
    IG_MWCC_VT_HEADER();
    virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5();
    virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11();
    virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15(); virtual void d16(); virtual void d17();
    virtual void d18(); virtual void d19(); virtual void d20(); virtual void d21(); virtual void d22(); virtual void d23();
    virtual void d24(); virtual void d25(); virtual void d26(); virtual void d27(); virtual void d28(); virtual void d29();
    virtual void d30(); virtual void d31(); virtual void d32(); virtual void d33(); virtual void d34(); virtual void d35();
    virtual void d36(); virtual void d37(); virtual void d38(); virtual void d39(); virtual void d40(); virtual void d41();
    virtual void d42(); virtual void d43(); virtual void d44(); virtual void d45(); virtual void d46(); virtual void d47();
    virtual void d48(); virtual void d49(); virtual void d50(); virtual void d51(); virtual void d52(); virtual void d53();
    virtual void d54(); virtual void d55(); virtual void d56(); virtual void d57(); virtual void d58(); virtual void d59();
    virtual void d60(); virtual void d61(); virtual void d62(); virtual void d63(); virtual void d64(); virtual void d65();
    virtual void d66(); virtual void d67(); virtual void d68(); virtual void d69(); virtual void d70(); virtual void d71();
    virtual void d72(); virtual void d73(); virtual void d74(); virtual void d75(); virtual void d76(); virtual void d77();
    virtual void slot();
};

extern "C" void fn_8004F6A8(void* pool) {
    fn_8004F7CC(lbl_802334EC, 1);
    fn_8004F7CC(lbl_802334F0, 1);
    lbl_802334EC = 0;
    lbl_802334F0 = 0;
    ((VtView78*)pool)->slot();
}
