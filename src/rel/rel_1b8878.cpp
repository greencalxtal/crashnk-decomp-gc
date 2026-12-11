// REL unit .text 0x1B8878..0x1B8948 (tu_1b8878).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): global teardown.
// Releases the singleton at lbl_1_bss_502AC through its +0x388 vtable and the
// payload's +0x2C slot, then returns the pool object and clears the four
// pointer fields at lbl_1_bss_4CBF8+0x4FC before the final reset call.

typedef unsigned int u32;
typedef signed int s32;

extern void* lbl_1_bss_502AC;
extern char lbl_1_bss_4CBF8[];
extern void* lbl_1_bss_730;
extern "C" void* fn_1_136A10(void*, int);
extern "C" void fn_1_1D4600();

extern "C" void fn_1_1B8878() {
    void* obj = lbl_1_bss_502AC;
    if (obj != 0) {
        void** vt = *(void***)((char*)obj + 0x388);
        void* payload = *(void**)obj;
        ((void (*)(void*, int))vt[0x224 / 4])(obj, -1);
        ((void (*)(void*, void*))(*(void***)payload)[0x2C / 4])(payload, lbl_1_bss_502AC);
        lbl_1_bss_502AC = 0;
    }
    void* pool = fn_1_136A10(*(void**)((char*)lbl_1_bss_730 + 0x54), 1);
    ((void (*)(void*, u32))(*(void***)pool)[0x2C / 4])(pool, *(u32*)(lbl_1_bss_4CBF8 + 0x4FC));
    *(u32*)(lbl_1_bss_4CBF8 + 0x4FC) = 0;
    *(u32*)(lbl_1_bss_4CBF8 + 0x500) = 0;
    *(u32*)(lbl_1_bss_4CBF8 + 0x504) = 0;
    *(u32*)(lbl_1_bss_4CBF8 + 0x508) = 0;
    fn_1_1D4600();
}
