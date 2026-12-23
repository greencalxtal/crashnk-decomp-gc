// Engine unit .text 0x80092484..0x800924D8: one forwarding helper that feeds
// a value from the argument object's vtable slot +0x120 into this object's
// slot +0x74 (1 function).
// Reconstructed from the retail disassembly; the call arguments were traced
// in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"
#include "ig/ig_vtable.h"

#define VT(obj) (*(void***)(obj))
typedef void* (*FnGet)(void*);
typedef void (*FnSet)(void*, void*);

extern "C" void fn_80092484(void* self, void* arg) {
    ((igObjectVtBig*)self)->v0x074(((igObjectVtBig*)arg)->v0x120(arg));
}
