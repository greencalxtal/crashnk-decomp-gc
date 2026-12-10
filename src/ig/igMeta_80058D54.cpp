// Engine unit .text 0x80058D54..0x80058D94: returns the class meta object of
// the current memory pool as an igMetaObjectRef (fn_80058D54).
#include "ig/ig_object.h"

extern "C" void* fn_800463D4(void* pool);

// The retail function only writes the returned pointer into the hidden result
// slot: igMetaObjectRef is one pointer and its constructor/destructor are not
// run. Returning a plain pointer wrapper reproduces that ABI without touching
// the reference count.
struct RawMetaRef {
    void* _p;
};

extern "C" RawMetaRef fn_80058D54() {
    RawMetaRef ref;
    ref._p = fn_800463D4(lbl_802329D0->_34);
    return ref;
}
