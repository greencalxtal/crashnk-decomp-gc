// Engine unit .text 0x8008D6DC..0x8008D70C: forwards a byte field of an
// object to a virtual slot of another (1 function).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"
#include "ig/ig_vtable.h"

struct Arg {
    igU8 _00[0x130];
    igU8 byte130;  // 0x130
};

typedef void (*Fn74)(void*, igU8);

extern "C" void fn_8008D6DC(void** self, Arg* arg) {
    ((igObjectVtBig*)self)->v0x074((void*)(igU32)arg->byte130);
}
