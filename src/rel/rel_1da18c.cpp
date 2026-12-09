// REL unit .text 0x1DA18C..0x1DA230 (VV rendering: object teardown and
// accessors for the class singletons).
//
// fn_1_1DA18C destroys the cached handle at 0x3C through its vtable and
// clears it; the rest return or set the singletons/globals the surrounding
// units share. Type, member and helper names are local placeholders: only
// offsets, vtable slots and call targets are verified from the retail code.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;

// The vptr of a Metrowerks PPC object points 8 bytes into the vtable, so the
// first declared virtual is at +0x8.
struct Rt {
    virtual void v(int arg);
};

struct Obj {
    u8 pad0[0x3C];
    Rt* unk3C;      // 0x3C
};

// Singleton object whose state word (+0x24) has bit 2 set once initialised.
struct Singleton {
    u8 pad0[0x24];
    u32 state;
};

extern s32 lbl_1_bss_53944;
extern void* lbl_1_bss_53618;
extern Singleton* lbl_1_bss_53260;
extern Singleton* lbl_1_bss_53290;

extern "C" {
void fn_80058A30(void* p);

void fn_1_1DA18C(Obj* self) {
    if (self->unk3C != 0) self->unk3C->v(1);
    self->unk3C = 0;
    fn_80058A30(self);
}

void* fn_1_1DA1E4() {
    return lbl_1_bss_53618;
}

void fn_1_1DA1F4(s32 x) {
    lbl_1_bss_53944 = x;
}

s32 fn_1_1DA200() {
    return lbl_1_bss_53944;
}

Singleton* fn_1_1DA210() {
    return lbl_1_bss_53260;
}

Singleton* fn_1_1DA220() {
    return lbl_1_bss_53290;
}
}
