// main_rel unit .text 0x7B230-0x7B2F4
// Adds a scaled count (from self+0x2c..0x30 and the global curve) to self+0x14,
// then calls fn_1_5739C(entry, self+0x1c) for every entry of the list arg.
#include "dolphin/types.h"

extern "C" void* lbl_1_bss_1E0A4;

extern "C" f32 fn_1_7C768(void* v);
extern "C" void fn_1_77854(void* out, void* list);
extern "C" void fn_1_77848(void* out, void* list);
extern "C" void fn_1_5739C(void* o, int flag);

extern "C" void fn_1_7B230(void* self_, void* arg) {
    char* self = (char*)self_;
    f32 v = fn_1_7C768(lbl_1_bss_1E0A4);
    f32 lo = *(f32*)(self + 0x2c);
    f32 hi = *(f32*)(self + 0x30);
    f32 f = v * (hi - lo) + lo;
    *(s32*)(self + 0x14) += (s32)f;
    void* it = 0;
    fn_1_77854(&it, arg);
    for (;;) {
        void* end = 0;
        fn_1_77848(&end, arg);
        if (it == end) {
            break;
        }
        fn_1_5739C(*(void**)((char*)it + 8), *(s32*)(self + 0x1c));
        it = *(void**)it;
    }
}
