//@ reference: fn_1_9BD1C
// object setup: writes the vtable word ${s1}, then the shared vtable word
// lbl_1_data_FCD0 after calling fn_1_235120(arg0, 0), then forwards the field
// at +4 with flag 0x11 when the short argument is positive.
#include "rel/twins.h"

extern "C" {
extern char ${s1};
extern char lbl_1_data_FCD0;
void fn_1_235120(void*, s32);
void fn_1_236F64(void*, void*, s32);

void* ${name}(void* arg0, s32 arg1) {
    if (arg0 != 0) {
        *(void**)arg0 = &${s1};
        if (arg0 != 0) {
            *(void**)arg0 = &lbl_1_data_FCD0;
            fn_1_235120(arg0, 0);
        }
        if ((short)arg1 > 0) {
            fn_1_236F64(arg0, *(void**)((char*)arg0 + 4), 0x11);
        }
    }
    return arg0;
}
}
