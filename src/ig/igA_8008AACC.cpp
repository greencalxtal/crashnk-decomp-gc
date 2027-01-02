// Engine unit .text 0x8008AACC..0x8008AB70: a stored pointer set from a
// helper, from a vtable slot and from a sub-object lookup (3 functions).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"
#include "ig/ig_vtable_header.h"

extern "C" {
void fn_800B3AE0(void* arg, igU32 value);
void* fn_800AE070(void* sub, igS32 value);
}

struct Owner {
    igU8 _00[0x0C];
    igU8 sub[0x1C - 0x0C];   // 0x0C
    void* p1C;              // 0x1C
};

extern "C" void fn_8008AACC(Owner* self, void* arg) {
    fn_800B3AE0(arg, *(igU32*)((char*)self + 0x1C));
}

struct VSlot100 {
    IG_MWCC_VT_HEADER();
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3C();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4C();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5C();
    virtual void v60();
    virtual void v64();
    virtual void v68();
    virtual void v6C();
    virtual void v70();
    virtual void v74();
    virtual void v78();
    virtual void v7C();
    virtual void v80();
    virtual void v84();
    virtual void v88();
    virtual void v8C();
    virtual void v90();
    virtual void v94();
    virtual void v98();
    virtual void v9C();
    virtual void vA0();
    virtual void vA4();
    virtual void vA8();
    virtual void vAC();
    virtual void vB0();
    virtual void vB4();
    virtual void vB8();
    virtual void vBC();
    virtual void vC0();
    virtual void vC4();
    virtual void vC8();
    virtual void vCC();
    virtual void vD0();
    virtual void vD4();
    virtual void vD8();
    virtual void vDC();
    virtual void vE0();
    virtual void vE4();
    virtual void vE8();
    virtual void vEC();
    virtual void vF0();
    virtual void vF4();
    virtual void vF8();
    virtual void vFC();
    virtual void* get();
};

extern "C" void fn_8008AAF8(Owner* self, void* arg) {
    self->p1C = ((VSlot100*)arg)->get();
}

extern "C" void fn_8008AB38(Owner* self) {
    self->p1C = fn_800AE070(self->sub, 1);
}
