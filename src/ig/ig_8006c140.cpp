// Engine unit .text 0x8006C140..0x8006C1A8 (1 function): creates a 0x14-byte
// igObject, runs its ctor, sets its vptr to lbl_801FC808, reads the engine
// context slot at +0x390 through it and destroys the temporary.
#include "ig/ig_object.h"

extern "C" {
extern char lbl_801FC808[];
void* __nw__8igObjectFUlP12igMemoryPool(igU32 size, void* pool);
void __dl__8igObjectFPv(void* self);
void __ct__8igObjectFv(void* self);
}

extern "C" void* fn_8006C140() {
    void* obj = __nw__8igObjectFUlP12igMemoryPool(0x14, 0);
    if (obj) {
        __ct__8igObjectFv(obj);
        *(void**)obj = (void*)lbl_801FC808;
    }
    void* result = *(void**)((char*)obj + lbl_802329D0->_390);
    __dl__8igObjectFPv(obj);
    return result;
}
