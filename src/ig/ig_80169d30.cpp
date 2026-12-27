// Engine unit .text 0x80169D30..0x80169D60 (fn_80169D30): calls virtual slot
// 0x64 of the object held at self+8, with that object as `this`.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

extern "C" void fn_80169D30(void* self, void* arg) {
    void* obj = *(void**)((char*)self + 0x8);
    void* vtbl = *(void**)obj;
    void (*fn)(void*, void*) = *(void (**)(void*, void*))((char*)vtbl + 0x64);
    fn(obj, arg);
}
