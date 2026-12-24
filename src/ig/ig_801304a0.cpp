// ig unit .text 0x801304A0-0x801304F0: forwards to the object at +0x68 (virtual slot 0x6C,
// with the argument); when that object is unset, sets the matrix at +0x20 to the product
// of itself and the argument (fn_800A67F4).
#include "ig/ig_twins.h"

extern "C" void fn_800A67F4(void* out, void* a, void* b);

extern "C" void fn_801304A0(igU8* self, void* arg) {
    igU8* sub = *(igU8**)(self + 0x68);
    if (!sub) {
        void* m = self + 0x20;
        fn_800A67F4(m, m, arg);
    } else {
        void** vt = *(void***)sub;
        ((void (*)(void*, void*))vt[0x6C / 4])(sub, arg);
    }
}
