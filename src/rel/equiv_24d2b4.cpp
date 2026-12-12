// REL unit .text 0x24D2B4..0x24D3CC (Havok physics): factory with two class
// names. For lbl_1_rodata_18D40, else lbl_1_rodata_18E2C, when
// fn_1_2526B8(arg1, name) succeeds it allocates 0x100 bytes through
// fn_1_236D64(size, 0x1A), writes the size at +4, constructs with
// fn_1_242978(p, arg2), stores vtable lbl_1_data_35164, runs fn_1_2419F0(p)
// and clears +0xFC/+0xF4/+0xF8; returns the object or 0.
// Read from build/GCNE7D/main_rel/asm/auto/tu_24d2b4.s.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;

#define W(p, o) (*(u32*)((u8*)(p) + (o)))

extern "C" u8 lbl_1_rodata_18D40[];
extern "C" u8 lbl_1_rodata_18E2C[];
extern "C" u8 lbl_1_data_35164[];
extern "C" u8 fn_1_2526B8(void* a, void* b);
extern "C" void* fn_1_236D64(s32 size, s32 tag);
extern "C" void fn_1_242978(void* p, void* a);
extern "C" void fn_1_2419F0(void* p);

static void* make(void* arg1, void* arg2) {
    u8* p = (u8*)fn_1_236D64(0x100, 0x1A);
    W(p, 4) = 0x100;
    if (p != 0) {
        fn_1_242978(p, arg2);
        W(p, 0) = (u32)lbl_1_data_35164;
        fn_1_2419F0(p);
        W(p, 0xFC) = 0;
        W(p, 0xF4) = 0;
        W(p, 0xF8) = 0;
    }
    return p;
}

extern "C" void* fn_1_24D2B4(void* self, void* arg1, void* arg2) {
    if (fn_1_2526B8(arg1, lbl_1_rodata_18D40))
        return make(arg1, arg2);
    if (fn_1_2526B8(arg1, lbl_1_rodata_18E2C))
        return make(arg1, arg2);
    return 0;
}
