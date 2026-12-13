// REL unit .text 0x1BA114..0x1BA18C (fn_1_1BA114): looks arg0+0 up in
// the container at lbl_1_bss_4DB08 (0x10-byte entries at +4, count at
// +0x10; entry pointer or null), then calls fn_1_1031B8 with the value
// of lbl_1_bss_43CDC, that entry, three zero words, the float at
// arg0+4 and the rodata float at lbl_1_rodata_170E8.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

extern "C" {
void fn_1_1031B8(void* ctx, void* entry, s32 a, s32 b, s32 c, f32 x, f32 y);
extern void* lbl_1_bss_43CDC;
extern f32 lbl_1_rodata_170E8;
}

struct Entry {
    u8 pad0[0x10];
};

struct Container {
    u32 pad0;
    Entry* array;  // 0x04
    u8 pad8[8];
    s32 count;     // 0x10
};

extern "C" {
extern Container* lbl_1_bss_4DB08;
}

struct Arg {
    s32 f0;  // 0x00
    f32 f4;  // 0x04
};

extern "C" void fn_1_1BA114(Arg* arg0) {
    s32 idx = arg0->f0;
    Container* cont = lbl_1_bss_4DB08;
    void* entry;
    if ((idx >= 0) && (idx < cont->count)) {
        entry = &cont->array[idx];
    } else {
        entry = 0;
    }
    fn_1_1031B8(lbl_1_bss_43CDC, entry, 0, 0, 0, arg0->f4, lbl_1_rodata_170E8);
}
