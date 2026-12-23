// REL unit .text 0x9FE24-0x9FE9C: fn_1_9FE24, the transform query. When
// fn_1_81B74 (on the global at lbl_1_bss_1ED2C) reports no, the two output
// blocks are filled by fn_1_A0320 for the given index.
//
// EQUIVALENT (docs/EQUIVALENT.md): same calls and argument order as retail;
// the branch is the same, only the register use differs.

typedef unsigned char u8;
typedef signed int s32;

extern "C" void* lbl_1_bss_1ED2C;
extern "C" u8 fn_1_81B74(void* a, s32 b, void* c, void* d);
extern "C" void fn_1_A0320(void* self, s32 idx, void* a3, void* a4, void* a5);

extern "C" void fn_1_9FE24(void* self, s32 idx, void* a3, void* a4, void* a5) {
    if ((u8)fn_1_81B74(lbl_1_bss_1ED2C, idx, a4, a5) == 0) {
        fn_1_A0320(self, idx, a3, a4, a5);
    }
}
