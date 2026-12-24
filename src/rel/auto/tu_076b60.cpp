// main_rel unit .text 0x76B60-0x76C10
// Constructor-like: sets this+4 to a data table, calls arg's virtual +0x1C
// with 0xC and, when that returns non-null, fills the returned object's
// vtable and two words from the global at lbl_1_bss_84C0.

typedef signed long s32;
typedef unsigned char u8;

extern "C" void fn_1_75A68(void* self, void* arg);
extern "C" void* lbl_1_bss_84C0;
extern "C" char lbl_1_data_E764[];
extern "C" char lbl_1_data_C10[];
extern "C" char lbl_1_data_BE0[];
extern "C" char lbl_1_data_AAC0[];

extern "C" void* fn_1_76B60(void* self, void* arg) {
    typedef void* (*GetFn)(void*, s32);
    fn_1_75A68(self, arg);
    *(void**)((char*)self + 0x4) = lbl_1_data_E764;
    *(u8*)((char*)self + 0x8) = 0;
    void** vt = *(void***)arg;
    void* r = ((GetFn)vt[0x1C / 4])(arg, 0xC);
    if (r != 0) {
        void* g = lbl_1_bss_84C0;
        void* r7 = *(void**)((char*)g + 0xC);
        void* r4 = *(void**)((char*)r7 + 0xC);
        // The three vtable stores to the same slot are kept in retail order.
        *(void**)r = lbl_1_data_C10;
        *(void**)r = lbl_1_data_BE0;
        *(void**)r = lbl_1_data_AAC0;
        *(void**)((char*)r + 0x4) = r4;
        *(void**)((char*)r + 0x8) = r4;
    }
    *(void**)((char*)self + 0xC) = r;
    return self;
}
