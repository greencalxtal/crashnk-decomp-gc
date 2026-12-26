// REL unit .text 0x1389D4..0x138A4C (auto/tu_1389d4): a fixed-size block
// initialiser and a two-store vtable setter.
//
// fn_1_1389D4 stores its argument at +0, minus one at +0x14, zeros at +0x18,
// a zero byte at +0x1C and +0x120, zeroes the four words at +4 and fills the
// 0x40 words at +0x20 with -1.
// fn_1_138A30 overwrites the pointer at +0 twice.
//
// Reconstructed from build/GCNE7D/main_rel/asm/auto/tu_1389d4.s.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef signed int s32;

extern "C" {
extern char lbl_1_data_E930[];
extern char lbl_1_data_18D84[];

void* fn_1_1389D4(char* self, s32 value);
void fn_1_138A30(void** self);
}

void* fn_1_1389D4(char* self, s32 value) {
    *(s32*)(self + 0x00) = value;
    *(s32*)(self + 0x14) = -1;
    *(s32*)(self + 0x18) = 0;
    *(char*)(self + 0x1C) = 0;
    *(s32*)(self + 0x120) = 0;
    for (int i = 0; i < 4; i++)
        *(s32*)(self + 4 + i * 4) = 0;
    for (int i = 0; i < 0x40; i++)
        *(s32*)(self + 0x20 + i * 4) = -1;
    return self;
}

void fn_1_138A30(void** self) {
    *self = lbl_1_data_E930;
    *self = lbl_1_data_18D84;
}
