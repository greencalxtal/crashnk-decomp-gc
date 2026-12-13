// REL unit .text 0x1F280C..0x1F291C: the lbl_1_bss_59824 holder
// lifecycle (register through fn_1_1F0698 and fn_1_1F13BC when the
// buffer byte is set, release-and-clear, and the +0x30 store gated
// on the holder being present). Verified against the retail
// disassembly. Type and member names are placeholders.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned long u32;
typedef signed long s32;

struct Rt {
    void** vt;
    u32 rc;
};

struct Holder {
    u8 pad00[0x10];
    s32 f10;          // +0x10
    u8 pad14[0x30 - 0x14];
    s32 f30;          // +0x30
};

struct GlobFB {
    u8 pad000[0x10];
    s32 f10;          // +0x10
};

extern "C" {
void fn_800590E4(void* p);
Rt* fn_1_1F0698(void* arg);
void fn_1_1F13BC(void* a, void* b);
extern GlobFB* lbl_1_bss_58FB8;
extern s8 lbl_1_bss_59820;
extern Rt* lbl_1_bss_59824;
}

extern "C" s32 fn_1_1F28EC(s32 arg0);

extern "C" s32 fn_1_1F280C(void* arg0, u8* arg1) {
    if (*arg1 != 0) {
        GlobFB* temp = lbl_1_bss_58FB8;
        lbl_1_bss_59824 = fn_1_1F0698(arg0);
        fn_1_1F13BC(lbl_1_bss_59824, arg1 + 4);
        fn_1_1F28EC(temp->f10);
    }
    lbl_1_bss_59820 = 1;
    return 1;
}

extern "C" s32 fn_1_1F2880() {
    Rt* p = lbl_1_bss_59824;
    if (p) {
        p->rc = p->rc - 1;
        if ((p->rc & 0x7FFFFF) == 0)
            fn_800590E4(p);
    }
    lbl_1_bss_59824 = 0;
    lbl_1_bss_59820 = 0;
    return 1;
}

extern "C" s32 fn_1_1F28EC(s32 arg0) {
    if (lbl_1_bss_59824 != 0) {
        s32 v = 1;
        if (arg0 > 0)
            v = arg0;
        ((Holder*)lbl_1_bss_59824)->f30 = v;
    }
    return 1;
}
