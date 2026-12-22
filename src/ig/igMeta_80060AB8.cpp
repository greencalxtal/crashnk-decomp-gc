// Engine unit .text 0x80060AB8..0x80060B70: creates an object, through the
// registered class when it is ready.
#include "ig/ig_types.h"

extern "C" void* lbl_80233930;
extern "C" void* fn_80058F80(igS32 size, void* a, void* b);
extern "C" void* fn_80060A7C(void*);
extern "C" void fn_80058A78(void*, void*);
extern "C" void* fn_800609C8(void*, void*, igS32);

extern "C" void* fn_80060AB8(void* arg) {
    void* result;
    if (lbl_80233930 && (*(igU32*)((char*)lbl_80233930 + 0x24) & 4)) {
        result = fn_80058F80(0x38, *(void**)((char*)lbl_80233930 + 0x20), arg);
        if (result)
            result = fn_80060A7C(result);
        fn_80058A78(result, lbl_80233930);
    } else {
        result = fn_80058F80(0x38, 0, arg);
        if (result)
            result = fn_800609C8(result, lbl_80233930, 1);
    }
    return result;
}
