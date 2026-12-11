// REL unit .text 0xDF474..0xDF5D0 (weapons: comma-separated list constructor).
//
// fn_1_DF474 runs the fn_1_CFD30 base constructor (incoming a2/a3/a4, a 3-float
// vector from lbl_1_rodata_157D8, 0x20, 0), stores the vtable pair at
// lbl_1_data_12468 / +0x10 at +4/+0x30, clears +0xD0/+0xE4, sets +0xE8 to
// 0x7416634C, then splits the string argument on ',' (and stops at the NUL):
// each token goes through fn_1_A2378 and up to 4 non-null results are kept at
// +0xD4. +0x24 is set at the end.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0df474.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;
typedef float f32;

extern "C" {
void fn_1_CFD30(void* self, void* a2, void* a3, void* a4, void* a5, s32 a6,
                s32 a7);
char* fn_1_A2378(char* self, const char* name);
unsigned long strlen(const char* s);
extern char lbl_1_data_12468[];
extern f32 lbl_1_rodata_157D8;
extern void* lbl_1_bss_23338;

void* fn_1_DF474(void* self, void* a2, void* a3, void* a4, const char* str) {
    f32 vec[3];
    vec[0] = lbl_1_rodata_157D8;
    vec[1] = lbl_1_rodata_157D8;
    vec[2] = lbl_1_rodata_157D8;
    fn_1_CFD30(self, a2, a3, a4, vec, 0x20, 0);
    *(void**)((u8*)self + 0x04) = lbl_1_data_12468;
    *(void**)((u8*)self + 0x30) = lbl_1_data_12468 + 0x10;
    *(u32*)((u8*)self + 0xD0) = 0;
    *(u32*)((u8*)self + 0xE4) = 0;
    *(u32*)((u8*)self + 0xE8) = 0x7416634C;

    void* mgr = *(void**)((u8*)lbl_1_bss_23338 + 0x14);
    u32 len = strlen(str) + 1;
    char buf[0x100];
    u32 n = 0;
    u32 k = 0;
    while (k < len) {
        char ch = str[k];
        if (ch == ',' || ch == 0) {
            buf[n] = 0;
            *(char**)((u8*)self + 0xD4 + *(u32*)((u8*)self + 0xD0) * 4) =
                fn_1_A2378((char*)mgr, buf);
            if (*(char**)((u8*)self + 0xD4 + *(u32*)((u8*)self + 0xD0) * 4) !=
                0) {
                (*(u32*)((u8*)self + 0xD0))++;
                if (*(u32*)((u8*)self + 0xD0) == 4)
                    break;
            }
            n = 0;
        } else {
            buf[n++] = ch;
            if (n >= 0x100)
                break;
        }
        k++;
    }
    *(u8*)((u8*)self + 0x24) = 1;
    return self;
}
}
