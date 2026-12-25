// Engine unit .text 0x80112798..0x80112854: fn_80112798 builds a 0x1C-byte
// igObject, reads the slot at the byte offset kept in the global context (+0x390)
// and destroys the object again. Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"

struct ProbeObj {
    void** vtable; // 0x00
    igU32 refCount; // 0x04
    void* ptr08; // 0x08
    igU8 _0C[0x10];
};

struct ProbeContext {
    igU8 _000[0x390];
    igU32 slot390; // 0x390: byte offset of the default-value slot
};

extern "C" {
extern ProbeContext* lbl_802329D0;
extern igU8 lbl_80218874[];
void* __nw__8igObjectFUlP12igMemoryPool(igU32 size, void* pool);
void __ct__8igObjectFv(void* self);
void __dl__8igObjectFPv(void* self);
void fn_800590E4(void* object);

void* fn_80112798(void);
}

extern "C" void* fn_80112798(void) {
    ProbeObj* obj = (ProbeObj*)__nw__8igObjectFUlP12igMemoryPool(0x1C, 0);
    void* value = 0;
    if (obj) {
        __ct__8igObjectFv(obj);
        obj->vtable = (void**)lbl_80218874;
        obj->ptr08 = 0;
    }
    // Retail loads the slot before the NULL test (faults on a failed allocation).
    value = *(void**)((igU8*)obj + lbl_802329D0->slot390);
    if (obj) {
        obj->vtable = (void**)lbl_80218874;
        ProbeObj* inner = (ProbeObj*)obj->ptr08;
        if (inner) {
            inner->refCount--;
            if ((inner->refCount & 0x7FFFFF) == 0)
                fn_800590E4(inner);
        }
        __dl__8igObjectFPv(obj);
    }
    return value;
}
