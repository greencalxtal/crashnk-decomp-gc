// port/src/ig_object.cpp - igObject base constructor and allocation operators
// for the port.
//
// The decompiled units src/ig/igMeta_8005894C.cpp (constructor),
// igMeta_80058FD8.cpp (operator new) and igMeta_80059028.cpp (operator delete)
// define these under their CodeWarrior names __ct__8igObjectFv,
// __nw__8igObjectFUlP12igMemoryPool and __dl__8igObjectFPv. CodeWarrior
// mangles the C++ members to those same names (which is why the units match
// the retail bytes), but the host compiler uses the Itanium ABI and emits
// _ZN8igObjectC1Ev/_ZN8igObjectC2Ev, _ZN8igObjectnwEjP12igMemoryPool and
// _ZN8igObjectdlEPv at every construction site in the port. Define the
// members here, port-only, so those resolve to the decompiled bodies instead
// of trap stubs.
//
// The constructor body is the decompiled one: store the class vtable pointer.
// In the port lbl_801FA810 (retail .data) is a guarded data stub, so the store
// is harmless and nothing should call through the vtable yet.
#include "ig/ig_object.h"

extern "C" char lbl_801FA810[];
extern "C" void* __nw__8igObjectFUlP12igMemoryPool(igSize size, igMemoryPool* pool);
extern "C" void __dl__8igObjectFPv(void* ptr);

igObject::igObject()
{
    *(void**)this = lbl_801FA810;
}

void* igObject::operator new(igSize size, igMemoryPool* pool)
{
    return __nw__8igObjectFUlP12igMemoryPool(size, pool);
}

void igObject::operator delete(void* ptr)
{
    __dl__8igObjectFPv(ptr);
}
