// Engine unit .text 0x80020084..0x80020174: instance creation of a class with
// two reference-counted object fields (1 function). Retail name unknown.
// Flags: cflags_engine in configure.py (GC/2.7).
//
// The class size is 0x18 and the two references sit at +0x10 and +0x14; the
// fields at +0x08/+0x0C are not read here. The result is read back from the
// new object at the offset the engine globals hold (+0x390) before the
// destructor releases both references (higher one first) and the object is
// freed with the igObject deallocator.

#include "ig/ig_object.h"

extern "C" char lbl_801F1054[]; // vtable of the class
extern "C" void* __nw__8igObjectFUlP12igMemoryPool(igU32 size, igU32 flag);
extern "C" void __ct__8igObjectFv(void* object);
extern "C" void __dl__8igObjectFPv(void* object);

struct T {
    igU32 _00; // vtable
    igU32 _04; // reference count
    igU32 _08;
    igU32 _0C;
    igRef<igObject> _10;
    igRef<igObject> _14;
};

extern "C" void* fn_80020084() {
    T* p = (T*)__nw__8igObjectFUlP12igMemoryPool(sizeof(T), 0);
    if (p) {
        __ct__8igObjectFv(p);
        *(void**)p = lbl_801F1054;
        p->_10._p = 0;
        p->_14._p = 0;
    }
    void* result = *(void**)((char*)p + lbl_802329D0->_390);
    if (p) {
        *(void**)p = lbl_801F1054;
        p->~T();
        __dl__8igObjectFPv(p);
    }
    return result;
}
