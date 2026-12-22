// REL unit .text 0xED74C..0xED9DC: destructor of the HUD text element (the
// attribute setter is in rel_ed9dc.cpp, the other methods in rel_edcc4.cpp).
//
// Offsets and call targets are verified from the retail disassembly. Names
// are placeholders.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;

#define NULL 0

extern "C" void fn_800590E4(void*);
extern "C" void fn_80006E00(void*);

// Refcounted object: count in the low 23 bits of +4.
struct RefObj {
    u32 pad0;
    u32 refs;
    void release() {
        refs--;
        if ((refs & 0x7FFFFF) == 0) {
            fn_800590E4(this);
        }
    }
};

struct Ref {
    RefObj* p;
};

// Explicit "= NULL" in a destructor body.
static inline void ref_reset(Ref& r) {
    if (r.p != NULL) {
        r.p->release();
    }
    r.p = NULL;
}

// Inlined member destructor (null-checks the member's address, as retail does).
static inline void ref_dtor(Ref* r) {
    if (r != NULL) {
        if (r->p != NULL) {
            r->p->release();
        }
    }
}

struct HudText {
    void* mgr;
    void* vtbl;
    char pad8[0x18];
    Ref unk20;
    Ref unk24;
    char pad28[0x64];
    Ref obj; // +0x8C: font
    u32 color0;
    u32 color1;
    Ref unk98;
    Ref unk9C;
    Ref unkA0;
    s32 align;
};

extern "C" u8 lbl_1_data_13500[];
extern "C" u8 lbl_1_data_13A08[];
extern "C" u8 lbl_1_data_13B60[];

extern "C" HudText* fn_1_ED74C(HudText* self, s16 flag) {
    if (self != NULL) {
        self->vtbl = lbl_1_data_13B60;
        ref_reset(self->obj);
        ref_reset(self->unk9C);
        ref_reset(self->unk98);
        ref_reset(self->unkA0);
        ref_dtor(&self->unkA0);
        ref_dtor(&self->unk9C);
        ref_dtor(&self->unk98);
        ref_dtor(&self->obj);
        if (self != NULL) {
            self->vtbl = lbl_1_data_13A08;
            ref_reset(self->unk20);
            ref_dtor(&self->unk24);
            ref_dtor(&self->unk20);
            if (self != NULL) {
                self->vtbl = lbl_1_data_13500;
            }
        }
        if (flag > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}
