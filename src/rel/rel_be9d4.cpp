// REL unit .text 0xBE9D4..0xBEAB4 (weapons: projectile hit dispatch).
//
// fn_1_BE9D4 resolves a hit against the owner pointer at +0x1C: the same
// pointer returns 1, a direct hit through the owner stored at arg+0x158 plays
// sound 0x14 through fn_1_C1530 on arg+0x88, otherwise virtual slot 0x30 of
// arg runs with (arg, owner).
// fn_1_BEA4C handles the hit by the type byte at arg+8 (0x1B/0x1C) through
// virtual slot 0x40, otherwise it forwards (self, arg) to fn_1_E024C and
// returns its result.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0be9d4.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed long s32;

struct Vtbl {
    u8 pad0[0x30];
    void (*fn30)(void*, void*);  // 0x30
    u8 pad34[0xC];
    void (*fn40)(void*, void*);  // 0x40
};

struct VObj {
    u8 pad0[4];
    Vtbl* unk4;  // 0x04
};

extern "C" {
void fn_1_C1530(void* self, s32 id, s32 flags);
s32 fn_1_E024C(void* self, void* arg);

s32 fn_1_BE9D4(void* self, void* arg) {
    void* owner = *(void**)((char*)self + 0x1C);
    if (arg == owner) {
        return 1;
    }
    if (owner != 0 && *(void**)((char*)arg + 0x158) == owner) {
        fn_1_C1530(*(void**)((char*)arg + 0x88), 0x14, 0);
        return 1;
    }
    ((VObj*)arg)->unk4->fn30(arg, owner);
    return 1;
}

s32 fn_1_BEA4C(void* self, void* arg) {
    void* owner = *(void**)((char*)self + 0x1C);
    u8 kind;
    if (owner != 0 && ((kind = *(u8*)((char*)arg + 8)) == 0x1B || kind == 0x1C)) {
        ((VObj*)arg)->unk4->fn40(arg, owner);
        return 1;
    }
    return fn_1_E024C(self, arg);
}
}
