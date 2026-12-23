// Engine unit .text 0x80058D54..0x80058D94: returns the class meta object of
// the current memory pool as an igMetaObjectRef (fn_80058D54).
#include "ig/ig_object.h"

extern "C" void* fn_800463D4(void* pool);

// The result is an igMetaObjectRef returned through the hidden result pointer
// (r3): the function writes the pointer there without touching the
// reference count. The pointer is spelled out, because a 4-byte struct
// returned by value comes back in r3 with GC/2.7 and nothing is stored.
extern "C" void fn_80058D54(void** out) {
    *out = fn_800463D4(lbl_802329D0->_34);
}
