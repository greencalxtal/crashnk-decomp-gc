// Engine unit .text 0x8008DF44..0x8008DF98: one forwarding helper that feeds
// a value from the argument object's vtable slot +0x3B8 into this object's
// slot +0x74 (1 function).
// Reconstructed from the retail disassembly; the call arguments were traced
// in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

#define VT(obj) (*(void***)(obj))
typedef void* (*FnGet)(void*);
typedef void (*FnSet)(void*, void*);

extern "C" void fn_8008DF44(void* self, void* arg) {
    void* value = ((FnGet)VT(arg)[0x3B8 / 4])(arg);
    ((FnSet)VT(self)[0x74 / 4])(self, value);
}
