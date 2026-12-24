// ig unit .text 0x80046518-0x80046578
// Engine unit (1 function): default-slot probe of the 0x10-byte class built
// by fn_80046424. Equivalent C.
#include "ig/ig_object.h"

extern "C" {
void __dl__8igObjectFPv(void* self);
void* __nw__8igObjectFUlP12igMemoryPool(igU32 size, void* pool);
void* fn_80046424(void* block);
}

extern "C" igU32 fn_80046518() {
    void* obj = __nw__8igObjectFUlP12igMemoryPool(0x10, 0);
    if (obj)
        obj = fn_80046424(obj);
    igU32 value = *(igU32*)((char*)obj + lbl_802329D0->_390);
    __dl__8igObjectFPv(obj);
    return value;
}
