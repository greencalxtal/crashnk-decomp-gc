// Engine unit .text 0x800B0F38..0x800B127C: eight wrappers of one object
// protocol: they call virtual slot 0x4C on the object (and on the argument
// for the pair form), ask a handler getter for a function pointer and forward
// the original arguments to it; the 0x800B1144 form loops over `count`
// 12-byte elements of the argument array (8 functions, equivalent in
// docs/EQUIVALENT.md).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"
#include "ig/ig_vtable.h"

extern "C" {
void* fn_800B0AD4(void*, void*);
void* fn_800B0B18(void*, void*);
void* fn_800B0B5C(void*);
void* fn_800B0B7C(void*);
void* fn_800B0B9C(void*);
void* fn_800B0BBC(void*);
void* fn_800B0BDC(void*);
}

struct VObj {
    void** vtable; // 0x00
};

// Virtual slot 0x4C of the object, returning whatever it returns.
static inline void* slot4C(VObj* o) {
    return ((igObjectVt0*)o)->v0x04C();
}

extern "C" void* fn_800B0F38(VObj* self, void* arg) {
    void* meta = slot4C(self);
    return ((void* (*)(VObj*, void*))fn_800B0B7C(meta))(self, arg);
}

extern "C" void* fn_800B0F94(VObj* self, VObj* other) {
    void* a = slot4C(other);
    void* b = slot4C(self);
    return ((void* (*)(VObj*, VObj*))fn_800B0AD4(b, a))(self, other);
}

extern "C" void* fn_800B1010(VObj* self, void* arg) {
    void* meta = slot4C(self);
    return ((void* (*)(VObj*, void*))fn_800B0B5C(meta))(self, arg);
}

extern "C" void fn_800B106C(VObj* self, VObj* other) {
    void* a = slot4C(other);
    void* b = slot4C(self);
    ((void (*)(VObj*, VObj*))fn_800B0B18(b, a))(self, other);
}

extern "C" void fn_800B10E8(VObj* self, void* arg) {
    void* meta = slot4C(self);
    ((void (*)(VObj*, void*))fn_800B0B9C(meta))(self, arg);
}

extern "C" void fn_800B1144(VObj* self, char* base, igS32 count) {
    void* meta = slot4C(self);
    void (*f)(VObj*, char*) = (void (*)(VObj*, char*))fn_800B0B9C(meta);
    for (igS32 i = 0; i < count; i++)
        f(self, base + i * 12);
}

extern "C" void fn_800B11C4(VObj* self, void* arg) {
    void* meta = slot4C(self);
    ((void (*)(VObj*, void*))fn_800B0BBC(meta))(self, arg);
}

extern "C" void fn_800B1220(VObj* self, void* arg) {
    void* meta = slot4C(self);
    ((void (*)(VObj*, void*))fn_800B0BDC(meta))(self, arg);
}
