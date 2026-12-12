// REL unit .text 0x2481AC..0x248220 (Havok physics): lazy init. When +0xEC is
// clear and arg is non-null it registers self->0xF4 with the global at
// lbl_1_bss_66474 through fn_1_23A750, calls fn_1_23A71C(arg, self->0xF4) and
// sets +0xEC; returns self->0xF4.
// Read from build/GCNE7D/main_rel/asm/auto/tu_2481ac.s.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).

typedef unsigned char u8;
typedef unsigned int u32;

#define B(p, o) (*(u8*)((u8*)(p) + (o)))
#define W(p, o) (*(u32*)((u8*)(p) + (o)))

extern "C" u8* lbl_1_bss_66474;
extern "C" void fn_1_23A750(void* a, u32 b);
extern "C" void fn_1_23A71C(void* a, u32 b);

extern "C" u32 fn_1_2481AC(void* self, void* arg) {
    if (B(self, 0xEC) == 0 && arg != 0) {
        fn_1_23A750((void*)lbl_1_bss_66474, W(self, 0xF4));
        fn_1_23A71C(arg, W(self, 0xF4));
        B(self, 0xEC) = 1;
    }
    return W(self, 0xF4);
}
