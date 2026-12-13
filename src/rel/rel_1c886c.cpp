// REL unit .text 0x1C886C..0x1C898C (from tu_1c886c).
//
// fn_1_1C886C(void): for each of the two pointer globals
//   lbl_1_bss_4F7B0 / lbl_1_bss_4F7B4 (value loaded): if non-null,
//   loop i < *(obj+0x10) (reloaded each iteration), stride 0x20:
//   fn_1_901C(*(obj+0x4)+i*0x20, &fn_1_1C9874, &fn_1_1C99F4,
//   *(*(lbl_1_bss_730)+0x58), same). The second global is only
//   processed when *(s32*)(*lbl_1_bss_28B0+0x180) == 0 and
//   *(s32*)(*lbl_1_bss_28B0+0x184) == 0.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef signed int s32;

extern "C" {
extern void* lbl_1_bss_4F7B0;
extern void* lbl_1_bss_4F7B4;
extern void* lbl_1_bss_730;
extern void* lbl_1_bss_28B0;
void fn_1_1C9874(void);
void fn_1_1C99F4(void);
void fn_1_901C(void* a, void* b, void* c, s32 d, s32 e);
}

static inline void loop886c(void* obj) {
    s32 i;
    s32 off;

    if (obj != 0) {
        i = 0;
        off = 0;
        while (i < *(s32*)((char*)obj + 0x10)) {
            s32 value = *(s32*)((char*)lbl_1_bss_730 + 0x58);
            fn_1_901C((char*)*(void**)((char*)obj + 4) + off,
                      (void*)&fn_1_1C9874, (void*)&fn_1_1C99F4, value, value);
            i++;
            off += 0x20;
        }
    }
}

extern "C" void fn_1_1C886C(void) {
    void* obj28;

    loop886c(lbl_1_bss_4F7B0);
    obj28 = lbl_1_bss_28B0;
    if (*(s32*)((char*)obj28 + 0x180) == 0 &&
        *(s32*)((char*)obj28 + 0x184) == 0) {
        loop886c(lbl_1_bss_4F7B4);
    }
}
