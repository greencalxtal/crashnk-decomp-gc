// REL unit .text 0x264330..0x2643C8 (Havok physics): lazy singleton getter.
// The byte lbl_1_bss_66B48 is a one-shot init flag that clears the global
// object pointer lbl_1_bss_66B44; the getter allocates the 0x70-byte object
// through fn_1_236D64(0x70, 0x13), writes its size word (+4 = 0x70), runs the
// constructor fn_1_265FBC on a non-null result, stores the global and calls
// fn_1_2372CC, then returns the global.
// Read from build/GCNE7D/main_rel/asm/auto/tu_264330.s.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, constants and
// stores; register choices only.

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;

#define B(p) (*(u8*)(p))
#define W(p, o) (*(u32*)((u8*)(p) + (o)))

extern "C" u8 lbl_1_bss_66B48;
extern "C" void* lbl_1_bss_66B44;

extern "C" void* fn_1_236D64(s32 size, s32 tag);
extern "C" void fn_1_265FBC(void* p);
extern "C" void fn_1_2372CC(void* p);

extern "C" void* fn_1_264330(void) {
    if (B(&lbl_1_bss_66B48) == 0) {
        B(&lbl_1_bss_66B48) = 1;
        lbl_1_bss_66B44 = 0;
    }
    if (lbl_1_bss_66B44 == 0) {
        void* p = fn_1_236D64(0x70, 0x13);
        W(p, 4) = 0x70;
        if (p != 0)
            fn_1_265FBC(p);
        lbl_1_bss_66B44 = p;
        fn_1_2372CC(p);
    }
    return lbl_1_bss_66B44;
}
