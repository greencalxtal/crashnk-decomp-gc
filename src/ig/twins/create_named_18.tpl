//@ reference: fn_80128370
// Default word of a temporary 0x18-byte named object: ${s3} is the igNamedObject vtable.
// force_active would keep an unused Str::~Str that calls the undefined operator delete(void*).
#pragma force_active off
#include "ig/ig_named_chain.h"
extern "C" char ${s4}[];
struct Leaf_${name} : named_chain::Named<named_chain::Str> {
    igU8 _0C[0x18 - 0x0C];
    Leaf_${name}() { vt = ${s4}; }
    ~Leaf_${name}() { vt = ${s4}; }
};
extern "C" igU32 ${name}() {
    Leaf_${name}* o = new Leaf_${name};
    igU32 value = *(igU32*)((igU8*)o + lbl_802329D0->_390);
    delete o;
    return value;
}
