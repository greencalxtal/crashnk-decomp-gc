// port/src/ig_object.cpp - igObject base constructor for the port.
//
// The decompiled unit src/ig/igMeta_8005894C.cpp defines the constructor
// under its CodeWarrior name __ct__8igObjectFv. CodeWarrior mangles the C++
// member igObject::igObject() to that same name (which is why the unit
// matches the retail bytes), but the host compiler uses the Itanium ABI and
// emits _ZN8igObjectC1Ev / _ZN8igObjectC2Ev at every construction site in
// the port. Define the member here, port-only, so both of those resolve to
// the decompiled body instead of a trap stub.
//
// The body is the decompiled one: store the class vtable pointer. In the
// port lbl_801FA810 (retail .data) is a guarded data stub, so the store is
// harmless and nothing should call through the vtable yet.
#include "ig/ig_object.h"

extern "C" char lbl_801FA810[];

igObject::igObject()
{
    *(void**)this = lbl_801FA810;
}
