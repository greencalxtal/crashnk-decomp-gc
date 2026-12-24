// ig unit .text 0x800E0808-0x800E08D0: create, read one engine offset, destroy
// a 0xC-byte igVisualContextCapabilityManager.
#include "ig/ig_twins.h"

extern "C" char lbl_80208E24[];
extern "C" char lbl_80212280[];

struct CapabilityManager {
    void* vtable;
    igU32 refCount;
    igRef<igObject> context;  // 0x8
};

extern "C" void* fn_800E0808() {
    igObject* obj = (igObject*)__nw__8igObjectFUlP12igMemoryPool(0xC, 0);
    if (obj) {
        __ct__8igObjectFv(obj);
        *(void**)obj = lbl_80208E24;
        *(void**)obj = lbl_80212280;
        ((CapabilityManager*)obj)->context._p = 0;
    }
    void* result = *(void**)((char*)obj + lbl_802329D0->_390);
    if (obj) {
        *(void**)obj = lbl_80212280;
        CapabilityManager* manager = (CapabilityManager*)obj;
        if (&manager->context && manager->context._p)
            manager->context._p->release();
        __dl__8igObjectFPv(obj);
    }
    return result;
}
