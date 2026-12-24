// main_rel unit .text 0x7A80C-0x7A830
#include "dolphin/types.h"

extern "C" void* fn_1_7A564(void* self);
extern "C" char lbl_1_data_E920[];

// Tail call: the sub-object one word before self.
extern "C" void* fn_1_7A80C(void* self) {
    return fn_1_7A564((char*)self - 4);
}

// Stores the factory word, the vtable (E920) and a cleared flag byte.
extern "C" void* fn_1_7A814(void* self, void* arg) {
    char* s = (char*)self;
    *(void**)s = arg;
    *(char**)(s + 4) = lbl_1_data_E920;
    *(u8*)(s + 8) = 0;
    return self;
}
