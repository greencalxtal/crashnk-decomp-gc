// Engine unit .text 0x80086FB4..0x8008714C: looks a key up in a container and
// returns the stored reference (1 function).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm.  The reference-count choreography is retail's: the
// slot-0x54 key is copied twice (each copy releasing its source), the
// middle copy is handed to fn_800872DC, and the value is copied once more
// before the return assignment.

#include "ig/ig_object.h"

#define VT(obj) (*(void***)(obj))

extern "C" {
igObject* fn_800877DC();
void fn_800872DC(igRef<igObject>* out, igObject* key, igRef<igObject>* value);
}

extern "C" igRef<igObject> fn_80086FB4(void* arg) {
    igRef<igObject> a = ((igRef<igObject> (*)(void*))VT(arg)[0x54 / 4])(arg);
    igRef<igObject> b(a);
    a.~igRef<igObject>();
    a._p = 0;
    igRef<igObject> c(b);
    igRef<igObject> value;
    fn_800872DC(&value, fn_800877DC(), &c);
    igRef<igObject> e(value);
    value.~igRef<igObject>();
    value._p = 0;
    c.~igRef<igObject>();
    c._p = 0;
    igRef<igObject> result(e);
    e.~igRef<igObject>();
    e._p = 0;
    b.~igRef<igObject>();
    b._p = 0;
    return result;
}
