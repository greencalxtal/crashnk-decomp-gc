// REL unit .text 0xD3ABC..0xD3B60 (weapons): item update/state gate.
// Carved from the head of auto/tu_0d3abc.cpp.
//
// fn_1_D3ABC runs the item update fn_1_CFF2C; if it returns false and the
// object's virtual slot 0x30 also returns false, the item is done (returns
// true). Otherwise it runs fn_1_D3B60 and mirrors the result into the 0xD1
// flag, setting the 0xC changed flag whenever the flag flips. Returns false
// when the item stays alive.
//
// Reconstructed from the retail disassembly
// (build/GCNE7D/main_rel/asm/auto/tu_0d3abc.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed long s32;

extern "C" {
s32 fn_1_CFF2C(void* self);
s32 fn_1_D3B60(void* self);
}

struct VTable {
    u8 pad0[0x30];
    s32 (*fn30)(void*);  // 0x30
};

struct ItemD3ABC {
    u8 pad0[4];
    VTable* vt;  // 0x4
    u8 pad8[4];
    u8 bC;       // 0xC
    u8 padD[0xC4];
    u8 bD1;      // 0xD1
};

extern "C" s32 fn_1_D3ABC(ItemD3ABC* self) {
    if (fn_1_CFF2C(self) == 0 && self->vt->fn30(self) != 0) {
        if (fn_1_D3B60(self) != 0) {
            if (self->bD1 == 0) {
                self->bC = 1;
                self->bD1 = 1;
            }
        } else if (self->bD1 != 0) {
            self->bC = 1;
            self->bD1 = 0;
        }
        return 0;
    }
    return 1;
}
