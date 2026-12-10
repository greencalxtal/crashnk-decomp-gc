// Engine unit .text 0x80071B00..0x80071BB8: pooled create-or-register wrapper
// of a 0x34-byte class (fn_80071B00). Same shape as fn_80053BE0 (igA_53be0.cpp):
// reuse the object from the class pool when it is registered, else allocate and
// construct. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
extern void* lbl_80233D30;
void* fn_80071AC4(void* self);
void* fn_800719D4(void* self, void* pool, igS32 flag);
void* fn_80058F80(igS32 size, void* a, void* b);
void fn_80058A78(void* self, void* name);
}

extern "C" void* fn_80071B00(void* arg) {
    void* result;
    void* global = lbl_80233D30;
    if (global && (*(igU32*)((char*)global + 0x24) & 4)) {
        void* p = fn_80058F80(0x34, *(void**)((char*)global + 0x20), arg);
        if (p)
            p = fn_80071AC4(p);
        result = p;
        fn_80058A78(result, lbl_80233D30);
    } else {
        void* p = fn_80058F80(0x34, 0, arg);
        if (p)
            p = fn_800719D4(p, lbl_80233D30, 1);
        result = p;
    }
    return result;
}
