// REL unit .text 0xDC44C..0xDC554 (weapons: release and destructor).
//
// fn_1_DC44C calls vtable +0x34 with 0 and clears +0xD0 when the argument is
// still the stored id; fn_1_DC49C runs the destructor chain (four vtable
// stores at +4) and frees with fn_80006E00 when the short argument is
// positive; fn_1_DC518 forwards the word at +0x1C to vtable +0x30 of the
// second object and returns 1.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0dc44c.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned short u16;
typedef unsigned long u32;

struct Vtbl {
    unsigned char pad0[0x30];
    void (*fn30)(void*, u32);   // 0x30
    void (*fn34)(void*, int);   // 0x34
};

struct Obj {
    unsigned char pad0[4];
    Vtbl* vt;         // 0x04
    unsigned char pad8[0x1C - 8];
    u32 unk1C;        // 0x1C
    unsigned char pad20[0xD0 - 0x20];
    u32 unkD0;        // 0xD0
};

struct Other {
    unsigned char pad0[4];
    Vtbl* vt;         // 0x04
};

extern "C" {
extern char lbl_1_data_12220;
extern char lbl_1_data_12588;
extern char lbl_1_data_1E1B0;
extern char lbl_1_data_1D70;
void fn_80006E00(void* p);

void fn_1_DC44C(Obj* self, u32 id) {
    if (id == self->unkD0) {
        self->vt->fn34(self, 0);
        self->unkD0 = 0;
    }
}

Obj* fn_1_DC49C(Obj* self, short a) {
    if (self) {
        self->vt = (Vtbl*)&lbl_1_data_12220;
        if (self) {
            self->vt = (Vtbl*)&lbl_1_data_12588;
            if (self) {
                self->vt = (Vtbl*)&lbl_1_data_1E1B0;
                if (self) {
                    self->vt = (Vtbl*)&lbl_1_data_1D70;
                }
            }
        }
        if (a > 0)
            fn_80006E00(self);
    }
    return self;
}

int fn_1_DC518(Obj* self, Other* o) {
    o->vt->fn30(o, self->unk1C);
    return 1;
}
}
