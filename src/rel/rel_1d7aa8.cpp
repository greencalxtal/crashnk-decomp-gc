// REL unit .text 0x1D7AA8..0x1D7BBC (VV rendering: refcounted handle helpers).
//
// Type, member and helper names are local placeholders: only offsets, call
// targets and the refcount protocol are verified from the retail code.
// fn_1_1D7BBC (retail keeps the handle in a stack slot and a copy in r31;
// GC/2.7 promotes it to r31) stays in auto/tu_1d7c58.cpp for a later round.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed short s16;
typedef unsigned long u32;
typedef signed long s32;

// Header of a refcounted object: vtable, then the reference count.
struct Rt {
    void** vt;
    u32 rc;
};

// Refcounted handle. The release is written out at the site: an out-of-line
// destructor would add a weak copy to .text that retail inlined away.
struct Ref {
    Rt* p;
    Ref(Rt* o) { p = o; }
};

extern "C" {
void fn_800590E4(void* p);
void fn_80112D54(void* self);
void fn_1_1DAA48(void* p, s16 flags);
void fn_1_236F64(void* p, int a, int b);
u32 fn_1_1D7844(Rt** handle, int* out);
}

// Object with a cached handle at 0x3C and its source at 0x40.
struct Cached {
    u8 pad0[0x3C];
    u32 unk3C;
    Rt* unk40;
};

extern "C" {

s32 fn_1_1D7AA8(s32 arg0, s16 arg1) {
    if (arg0 != 0) {
        if (arg0 != 0) {
            if (arg0 != 0) {
                fn_1_1DAA48((void*)arg0, 0);
            }
        }
        if (arg1 > 0) {
            fn_1_236F64((void*)arg0, 0xC, 0xE);
        }
    }
    return arg0;
}

void fn_1_1D7B0C(void* self) {
    fn_80112D54(self);
}

void fn_1_1D7B2C(Cached* self) {
    fn_80112D54(self);
    if (self->unk3C == 0) {
        Ref h(self->unk40);
        if (h.p) h.p->rc = h.p->rc + 1;
        self->unk3C = fn_1_1D7844(&h.p, 0);
        if (h.p) {
            h.p->rc = h.p->rc - 1;
            if ((h.p->rc & 0x7FFFFF) == 0) fn_800590E4(h.p);
        }
    }
}

}
