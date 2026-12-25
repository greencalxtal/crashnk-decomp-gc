// REL unit .text 0xC6AD0..0xC6C18 (weapons: spawn-effect constructor/update).
//
// Both functions forward their own integer arguments to the base
// constructor (fn_1_C3828 / fn_1_C3974) with a fixed 5th argument 0x2B and
// the float at +4 of the manager object, then store the two-level vtable at
// +4/+0x30 and set the byte at +0x100. fn_1_C6B30 also fills +0x74 from the
// manager (indexed by the +0x58 mode of the lbl_1_bss_27C0 object), reads
// +0x18 into +0x7C and adds the result of the virtual call at slot +0x20 with
// the manager's +0x1C float.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0c6ad0.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;
typedef float f32;

typedef f32 (*VCall)(void*, f32);

struct Mgr {
    u8 pad0[4];
    f32 unk4;      // 0x04
    u8 pad8[4];
    f32 unkC;      // 0x0C
    f32 unk10;     // 0x10
    u8 pad14[4];
    f32 unk18;     // 0x18
    f32 unk1C;     // 0x1C
};

struct Sub {
    u8 pad0[0x58];
    s32 unk58;     // 0x58
};

struct Obj {
    u8 pad0[4];
    void* vt;      // 0x04
    u8 pad8[0x30 - 8];
    void* vt30;    // 0x30
    u8 pad34[0x74 - 0x34];
    f32 unk74;     // 0x74
    u8 pad78[4];
    f32 unk7C;     // 0x7C
    u8 pad80[0x80];
    u8 unk100;     // 0x100
};

extern "C" {
extern Mgr* lbl_1_bss_3ECF0;
extern void* lbl_1_bss_27C0;
extern void* lbl_1_bss_730;
struct Sub98 {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual f32 get(f32 x); // 0x20
};
struct Host730 {
    u8 pad[0x98];
    Sub98 sub;
};
extern u32 lbl_1_data_11888;

void fn_1_C3828(void* self, void* a, void* b, void* c, s32 d, f32 e);
void fn_1_C3974(void* self, void* a, void* b, void* c, void* d, s32 e, f32 f);

void* fn_1_C6AD0(void* self, void* a, void* b, void* c) {
    fn_1_C3828(self, a, b, c, 0x2B, lbl_1_bss_3ECF0->unk4);
    *(void**)((u8*)self + 4) = &lbl_1_data_11888;
    *(void**)((u8*)self + 0x30) = (u8*)&lbl_1_data_11888 + 0x10;
    *((u8*)self + 0x100) = 1;
    return self;
}

void* fn_1_C6B30(void* self, void* a, void* b, void* c, void* d) {
    Obj* o = (Obj*)self;
    Mgr* mgr = lbl_1_bss_3ECF0;
    f32 r;

    fn_1_C3974(self, a, b, c, d, 0x2B, mgr->unk4);
    o->vt = &lbl_1_data_11888;
    o->vt30 = (u8*)&lbl_1_data_11888 + 0x10;
    o->unk100 = 1;
    if (((Sub*)lbl_1_bss_27C0)->unk58 == 0xB)
        o->unk74 = lbl_1_bss_3ECF0->unk10;
    else
        o->unk74 = lbl_1_bss_3ECF0->unkC;
    o->unk7C = lbl_1_bss_3ECF0->unk18;
    r = ((Host730*)lbl_1_bss_730)->sub.get(lbl_1_bss_3ECF0->unk1C);
    o->unk7C += r;
    return self;
}
}
