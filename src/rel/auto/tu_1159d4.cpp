// REL unit .text 0x1159D4..0x115B60 (auto/tu_1159d4): sums a per-slot table
// selected by the global state word at lbl_1_bss_28B0+0x184. Equivalent: the
// retail branch order is kept, scheduling and register use are not.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef signed int s32;

extern "C" {
extern void* lbl_1_bss_28B0;
extern void* lbl_1_bss_53058;
s32 fn_1_1D4A84(void* h, s32 index);
s32 fn_1_1D4A40(void* h);
s32 fn_1_1D4A4C(void* h, s32 index);
}

extern "C" s32 fn_1_1159D4(s32 index, char* table) {
    char* g = (char*)lbl_1_bss_28B0;
    s32 state = *(s32*)(g + 0x184);
    s32 sum;

    if (state == 0x11) {
        return fn_1_1D4A84(lbl_1_bss_53058, index);
    }
    if (state == 0xD) {
        char* base = table + index * 32;
        sum = *(s32*)(g + 0x1A0);
        for (s32 j = 0; j < fn_1_1D4A40(lbl_1_bss_53058); j++) {
            sum -= *(s32*)(base + 0x100 + j * 4);
        }
        return sum;
    }
    if (state == 0xF) {
        if (*(s32*)(g + 0x18C) != 0) {
            fn_1_1D4A4C(lbl_1_bss_53058, index);
        }
        return *(s32*)(table + index * 36);
    }

    s32 r26 = -1;
    if (*(s32*)(g + 0x18C) != 0) {
        r26 = fn_1_1D4A4C(lbl_1_bss_53058, index);
    }
    char* base = table + index * 32;
    sum = 0;
    for (s32 j = 0; j < fn_1_1D4A40(lbl_1_bss_53058); j++) {
        bool hit = false;
        if (r26 != -1) {
            hit = fn_1_1D4A4C(lbl_1_bss_53058, j) == r26;
        }
        if (!hit) {
            hit = (index == j);
        }
        s32 v = *(s32*)(base + j * 4);
        if (hit) {
            sum -= v;
        } else {
            sum += v;
        }
    }
    return sum;
}
