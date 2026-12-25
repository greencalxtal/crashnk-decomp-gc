// REL unit .text 0xC78C4..0xC7A00 (weapons: effect constructor/destructor).
//
// fn_1_C78C4 forwards its integer arguments to fn_1_C3974 with 0x30 and the
// manager float at +0x4C, stores the two-level vtable at +4/+0x30, takes
// +0x74/+0x7C from the manager, adds the virtual-call result at slot +0x20
// and increments the global refcount at +0x20. fn_1_C7984 is the destructor:
// same vtable, refcount decrement, fn_1_C3AEC(this, 0) and a guarded delete.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0c78c4.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed short s16;
typedef signed long s32;
typedef float f32;

typedef f32 (*VCall)(void*, f32);

struct Mgr {
    u8 pad0[0x4C];
    f32 unk4C;     // 0x4C
    f32 unk50;     // 0x50
    u8 pad54[4];
    f32 unk58;     // 0x58
    f32 unk5C;     // 0x5C
};

struct Counted {
    u8 pad0[0x20];
    u32 refcount;  // 0x20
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
};

extern "C" {
extern Mgr* lbl_1_bss_3ECF0;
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
extern Counted* lbl_1_bss_36DB4;
extern u32 lbl_1_data_11900;

void fn_1_C3974(void* self, void* a, void* b, void* c, void* d, s32 e, f32 f);
void fn_1_C3AEC(void* self, s32 flags);
void fn_80006E00(void* self);

void* fn_1_C78C4(void* self, void* a, void* b, void* c, void* d) {
    Obj* o = (Obj*)self;
    Mgr* mgr = lbl_1_bss_3ECF0;
    f32 r;

    fn_1_C3974(self, a, b, c, d, 0x30, mgr->unk4C);
    o->vt = &lbl_1_data_11900;
    o->vt30 = (u8*)&lbl_1_data_11900 + 0x10;
    o->unk74 = lbl_1_bss_3ECF0->unk50;
    o->unk7C = lbl_1_bss_3ECF0->unk58;
    r = ((Host730*)lbl_1_bss_730)->sub.get(lbl_1_bss_3ECF0->unk5C);
    o->unk7C += r;
    lbl_1_bss_36DB4->refcount += 1;
    return self;
}

void* fn_1_C7984(void* self, s16 flags) {
    if (self) {
        *(void**)((u8*)self + 4) = &lbl_1_data_11900;
        *(void**)((u8*)self + 0x30) = (u8*)&lbl_1_data_11900 + 0x10;
        lbl_1_bss_36DB4->refcount -= 1;
        fn_1_C3AEC(self, 0);
        if (flags > 0)
            fn_80006E00(self);
    }
    return self;
}
}
