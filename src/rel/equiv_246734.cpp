// REL unit .text 0x246734..0x2467D8 (Havok physics): factory. When
// fn_1_2526B8(arg1, &lbl_1_rodata_185F0) succeeds it allocates 0xF8 bytes
// through fn_1_236D64(size, 0x1A), writes the size at +4, constructs with
// fn_1_23FCA0(p, arg2), stores vtable lbl_1_data_34C84, runs fn_1_2419F0(p) and
// clears +0xF4; returns the object or 0.
// Read from build/GCNE7D/main_rel/asm/auto/tu_246734.s.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;

#define W(p, o) (*(u32*)((u8*)(p) + (o)))

extern "C" u8 lbl_1_rodata_185F0[];
extern "C" u8 lbl_1_data_34C84[];
extern "C" u8 fn_1_2526B8(void* a, void* b);
extern "C" void* fn_1_236D64(s32 size, s32 tag);
extern "C" void fn_1_23FCA0(void* p, void* a);
extern "C" void fn_1_2419F0(void* p);

extern "C" void* fn_1_246734(void* self, void* arg1, void* arg2) {
    if (fn_1_2526B8(arg1, lbl_1_rodata_185F0)) {
        u8* p = (u8*)fn_1_236D64(0xF8, 0x1A);
        W(p, 4) = 0xF8;
        if (p != 0) {
            fn_1_23FCA0(p, arg2);
            W(p, 0) = (u32)lbl_1_data_34C84;
            fn_1_2419F0(p);
            W(p, 0xF4) = 0;
        }
        return p;
    }
    return 0;
}
