// REL unit .text 0x1694F8..0x169634 (was auto/tu_1694f8, 316 bytes).
// fn_1_1694F8 matches byte for byte; fn_1_169540 is equivalent (see
// docs/EQUIVALENT.md).
// fn_1_1694F8: releases the handles at self+4 and self+8.
// fn_1_169540: stores the pair (a, b) into the singleton at lbl_1_bss_49064,
// calls the virtual slot 0x1C of the object reached from the singleton's
// +0x10 object, releases the handles at self+4, +8 and +0xC, moves the
// rate counter at self+0x14 one step toward the clamped distance
// (a - self+0x10, at most 50), calls the virtual slot 0x20 with the halved
// counter, and stores a at self+0x10.
//
// The virtual calls read the vptr at obj->+4 -> X, then X->+4 -> vtable.

extern "C" {
extern void* lbl_1_bss_49064;
void fn_1_1760E8(void*);
void fn_1_16CD24(void*);
void fn_1_172DF4(void*);
void fn_1_16BF90(void*);
void fn_1_16F22C(void*);

void fn_1_1694F8(char* self) {
    if (*(void**)(self + 4) != 0)
        fn_1_1760E8(*(void**)(self + 4));
    if (*(void**)(self + 8) != 0)
        fn_1_16CD24(*(void**)(self + 8));
}

void fn_1_169540(char* self, unsigned a, unsigned b) {
    char* g = (char*)lbl_1_bss_49064;
    char* obj = *(char**)(g + 0x10);
    *(unsigned*)(g + 0x9E8) = a;
    *(unsigned*)(g + 0x9EC) = b;
    if (obj != 0) {
        char* x = *(char**)(obj + 4);
        void** vt = *(void***)(x + 4);
        void (*fn)(void*) = (void (*)(void*))vt[7];
        fn(x);
    }
    if (*(void**)(self + 4) != 0)
        fn_1_172DF4(*(void**)(self + 4));
    if (*(void**)(self + 8) != 0)
        fn_1_16BF90(*(void**)(self + 8));
    if (*(void**)(self + 0xC) != 0)
        fn_1_16F22C(*(void**)(self + 0xC));

    unsigned d = a - *(unsigned*)(self + 0x10);
    if (d > 50)
        d = 50;
    unsigned cur = *(unsigned*)(self + 0x14);
    if (d < cur)
        *(unsigned*)(self + 0x14) = cur >> 1;
    else if (d > cur)
        *(unsigned*)(self + 0x14) = cur + 1;

    if (obj != 0) {
        char* x = *(char**)(obj + 4);
        void** vt = *(void***)(x + 4);
        void (*fn)(void*, unsigned) = (void (*)(void*, unsigned))vt[8];
        fn(x, *(unsigned*)(self + 0x14) >> 1);
    }
    *(unsigned*)(self + 0x10) = a;
}
}
