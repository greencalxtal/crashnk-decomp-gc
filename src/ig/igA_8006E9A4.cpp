// Engine unit .text 0x8006E9A4..0x8006EA1C: clears up to 0x40 registered
// slots, notifying each owner (1 function, equivalent in
// docs/EQUIVALENT.md).
#include "ig/ig_object.h"
#include "ig/ig_vtable_header.h"

// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

extern "C" {
extern void* lbl_80233B7C[0x40];
}

struct Ig8006Obj {
    IG_MWCC_VT_HEADER();
    virtual void d00();
    virtual void d01();
    virtual void d02();
    virtual void d03();
    virtual void d04();
    virtual void d05();
    virtual void d06();
    virtual void d07();
    virtual void d08();
    virtual void d09();
    virtual void d10();
    virtual void d11();
    virtual void d12();
    virtual void d13();
    virtual void d14();
    virtual void d15();
    virtual void d16();
    virtual void d17();
    virtual void d18();
    virtual void d19();
    virtual void d20();
    virtual void d21();
    virtual void d22();
    virtual void d23();
    virtual void d24();
    virtual void d25();
    virtual void d26();
    virtual void d27();
    virtual void d28();
    virtual void d29();
    virtual void release(void* x);
};

extern "C" void fn_8006E9A4(void** arg0) {
    igU32 i = 0;
    while (i < 0x40) {
        if (lbl_80233B7C[i] != 0) {
            ((Ig8006Obj*)arg0)->release(lbl_80233B7C[i]);
            lbl_80233B7C[i] = 0;
        }
        i++;
    }
}
