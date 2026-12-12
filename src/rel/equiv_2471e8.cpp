// REL unit .text 0x2471E8..0x24728C (Havok physics): factory. When
// fn_1_2526B8(arg1, &lbl_1_rodata_18658) succeeds it allocates 0x108 bytes
// through fn_1_236D64(size, 0x1A), writes the size at +4, constructs with
// fn_1_24319C(p, arg2), stores vtable lbl_1_data_34D7C, runs fn_1_2419F0(p) and
// clears +0x104; returns the object or 0.
// Read from build/GCNE7D/main_rel/asm/auto/tu_2471e8.s.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;

#define W(p, o) (*(u32*)((u8*)(p) + (o)))

extern "C" u8 lbl_1_rodata_18658[];
extern "C" u8 lbl_1_data_34D7C[];
extern "C" u8 fn_1_2526B8(void* a, void* b);
extern "C" void* fn_1_236D64(s32 size, s32 tag);
extern "C" void fn_1_24319C(void* p, void* a);
extern "C" void fn_1_2419F0(void* p);

extern "C" void* fn_1_2471E8(void* self, void* arg1, void* arg2) {
    if (fn_1_2526B8(arg1, lbl_1_rodata_18658)) {
        u8* p = (u8*)fn_1_236D64(0x108, 0x1A);
        W(p, 4) = 0x108;
        if (p != 0) {
            fn_1_24319C(p, arg2);
            W(p, 0) = (u32)lbl_1_data_34D7C;
            fn_1_2419F0(p);
            W(p, 0x104) = 0;
        }
        return p;
    }
    return 0;
}
