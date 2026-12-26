// Engine unit .text 0x80086FB4..0x8008714C: looks a key up in a container and
// returns the stored reference (1 function).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. The retail code builds the key from the argument's
// vtable slot +0x54, copies it through three igRef temporaries and releases
// them in turn; the source below keeps the same reference-counted lifetimes
// with fewer copies. ref and index only pass through to that slot. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

#define VT(obj) (*(void***)(obj))

extern "C" {
igObject* fn_800877DC();
void fn_800872DC(igRef<igObject>* out, igObject* key, igRef<igObject>* value);
}

extern "C" igRef<igObject> fn_80086FB4(void* arg, void* ref, igS32 index) {
    igRef<igObject> key = ((igRef<igObject> (*)(void*, void*, igS32))VT(arg)[0x54 / 4])(arg, ref, index);
    igRef<igObject> value;
    fn_800872DC(&value, fn_800877DC(), &key);
    return value;
}
