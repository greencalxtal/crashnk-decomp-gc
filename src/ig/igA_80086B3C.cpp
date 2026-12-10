// Engine unit .text 0x80086B3C..0x80086B90: one forwarding helper that feeds
// a value from the argument object's vtable slot +0x358 into this object's
// slot +0x74 (1 function).
// Reconstructed from the retail disassembly; the call arguments were traced
// in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

typedef void* (*FnGet)(void*);
typedef void (*FnSet)(void*, void*);

#define VF(obj, off) (*(void**)((char*)*(void**)(obj) + (off)))

extern "C" void fn_80086B3C(void* self, void* arg) {
    void* value = ((FnGet)VF(arg, 0x358))(arg);
    ((FnSet)VF(self, 0x74))(self, value);
}
