// Engine unit .text 0x80057644..0x800576FC: creates and registers an instance
// of the lbl_801FA1D8 class (1 function).
#include "ig/ig_object.h"

extern "C" {
extern void* lbl_80233650;
void* fn_80058F80(igS32 size, void* a, void* b);
void* fn_80057600(void* self);
void fn_80058A78(void* self, void* name);
void* fn_8005606C(void* self, void* a, igS32 b);
}

extern "C" void* fn_80057644(void* arg) {
    void* result;
    void* global = lbl_80233650;
    if (global && (*(igU32*)((char*)global + 0x24) & 4)) {
        void* p = fn_80058F80(0x64, *(void**)((char*)global + 0x20), arg);
        if (p)
            p = fn_80057600(p);
        result = p;
        fn_80058A78(result, lbl_80233650);
    } else {
        void* p = fn_80058F80(0x64, 0, arg);
        if (p)
            p = fn_8005606C(p, lbl_80233650, 1);
        result = p;
    }
    return result;
}
