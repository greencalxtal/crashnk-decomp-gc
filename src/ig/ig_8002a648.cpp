// Engine unit .text 0x8002A648..0x8002A720: temporary probe object with one string member (fn_8002A648).
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

extern "C" char __vt__13igNamedObject[], lbl_801F2F50[];

struct Probe8002A648 {
    void* vtable;
    igU32 refCount;
    char* name;
};

extern "C" void* fn_8002A648() {
    Probe8002A648* o = (Probe8002A648*)__nw__8igObjectFUlP12igMemoryPool(0x1C, 0);
    if (o != 0) {
        __ct__8igObjectFv(o);
        o->vtable = __vt__13igNamedObject;
        o->name = 0;
        o->vtable = lbl_801F2F50;
    }
    void* result = *(void**)((char*)o + lbl_802329D0->_390);
    if (o != 0) {
        o->vtable = lbl_801F2F50;
        if (o != 0) {
            o->vtable = __vt__13igNamedObject;
            if (&o->name != 0) {
                char* p = o->name;
                if (p != 0) {
                    igU32* h = (igU32*)(p - 8);
                    igU32 n = h[1] - 1;
                    h[1] = n;
                    if (n == 0)
                        fn_8006BD54((void*)h[0], h);
                }
            }
        }
        __dl__8igObjectFPv(o);
    }
    return result;
}
