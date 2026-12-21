// REL unit .text 0x11310..0x11458 (was auto/tu_011310). Three functions:
//   fn_1_11310 / fn_1_11358: load a pointer from the global at lbl_1_bss_730
//     (offset 0x58 / 0x60), pass it to fn_1_17E5E0, store the result at
//     self+0x1C, then call fn_1_10E4C(self) (the common tail).
//   fn_1_113A0: releases the three refcounted handles at self+0x1C, +0x20 and
//     +0x24 (decrement the count at +4; free through fn_800590E4 when the low
//     23 bits reach zero) and clears each slot. Same body as fn_1_11458.

extern "C" {
extern void* lbl_1_bss_730;
void* fn_1_17E5E0(void*);
void fn_1_10E4C(void*);
void fn_800590E4(void*);

void fn_1_11310(char* self) {
    void* obj = fn_1_17E5E0(*(void**)((char*)lbl_1_bss_730 + 0x58));
    *(void**)(self + 0x1C) = obj;
    fn_1_10E4C(self);
}

void fn_1_11358(char* self) {
    void* obj = fn_1_17E5E0(*(void**)((char*)lbl_1_bss_730 + 0x60));
    *(void**)(self + 0x1C) = obj;
    fn_1_10E4C(self);
}

void fn_1_113A0(char* self) {
    char* o = *(char**)(self + 0x1C);
    if (o != 0) {
        int c = *(int*)(o + 4) - 1;
        *(int*)(o + 4) = c;
        if ((*(volatile int*)(o + 4) & 0x7FFFFF) == 0)
            fn_800590E4(o);
        *(void**)(self + 0x1C) = 0;
    }
    o = *(char**)(self + 0x20);
    if (o != 0) {
        int c = *(int*)(o + 4) - 1;
        *(int*)(o + 4) = c;
        if ((*(volatile int*)(o + 4) & 0x7FFFFF) == 0)
            fn_800590E4(o);
        *(void**)(self + 0x20) = 0;
    }
    o = *(char**)(self + 0x24);
    if (o != 0) {
        int c = *(int*)(o + 4) - 1;
        *(int*)(o + 4) = c;
        if ((*(volatile int*)(o + 4) & 0x7FFFFF) == 0)
            fn_800590E4(o);
        *(void**)(self + 0x24) = 0;
    }
}
}
