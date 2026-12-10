// Engine unit .text 0x8006A048..0x8006A100: pooled create-or-register wrapper
// of a 0x3c-byte class (fn_8006A048). Same shape as fn_80053BE0 (igA_53be0.cpp):
// reuse the object from the class pool when it is registered, else allocate and
// construct. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
extern void* lbl_80233ADC;
void* fn_8006A00C(void* self);
void* fn_80069F50(void* self, void* pool, igS32 flag);
void* fn_80058F80(igS32 size, void* a, void* b);
void fn_80058A78(void* self, void* name);
}

extern "C" void* fn_8006A048(void* arg) {
    void* result;
    void* global = lbl_80233ADC;
    if (global && (*(igU32*)((char*)global + 0x24) & 4)) {
        void* p = fn_80058F80(0x3c, *(void**)((char*)global + 0x20), arg);
        if (p)
            p = fn_8006A00C(p);
        result = p;
        fn_80058A78(result, lbl_80233ADC);
    } else {
        void* p = fn_80058F80(0x3c, 0, arg);
        if (p)
            p = fn_80069F50(p, lbl_80233ADC, 1);
        result = p;
    }
    return result;
}
