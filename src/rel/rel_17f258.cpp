// REL unit .text 0x17F258..0x17F2EC (auto/tu_17f258, fn_1_17F258, 148 B).
// The task card gave 0x17F354, which is a stale offset: symbols_rel.txt has
// fn_1_17F258 at 0x17F258, size 0x94, and that is the range built here.
//
// Registered as a callback: the caller at 0x17F204 passes fn_1_17F258 to
// fn_801361BC. For each item of holder->+0x20 (a vector, count at +0x8, items
// at +0x10) it calls fn_1_185D38(item, arg), re-reading the count on every
// pass. Afterwards it bumps the 64-bit key lbl_1_bss_49D50 by one (the key
// fn_1_185D38 compares against) and returns 0.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same 37 instructions and
// relocations as retail; the prologue differs in schedule only (retail:
// li r30 / mr r28 / mr r29 / mr r31,r30; here: mr r28 / mr r29 / li r30 /
// li r31). Two source shapes (for, while) gave the same codegen.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned long long u64;

struct Vec {
    u8 pad00[0x8];
    s32 count;  // 0x8
    u8 pad0C[0x4];
    void** items;  // 0x10
};

struct Holder {
    u8 pad00[0x20];
    Vec* f20;  // 0x20
};

extern "C" {
extern u64 lbl_1_bss_49D50;
s32 fn_1_185D38(void* self, void* arg);
}

extern "C" s32 fn_1_17F258(void* arg, Holder* holder) {
    for (s32 i = 0; i < holder->f20->count; i++) {
        fn_1_185D38(holder->f20->items[i], arg);
    }
    lbl_1_bss_49D50 += 1;
    return 0;
}
