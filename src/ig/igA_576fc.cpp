// Engine unit .text 0x800576FC..0x800577A8: builds a lbl_801FA1D8 instance
// through the context slot and destroys the temporary (1 function).
#include "ig/ig_object.h"

extern "C" {
extern char lbl_801FA1D8[];
void* fn_80057600(void* self);
void* __nw__8igObjectFUlP12igMemoryPool(igU32 size, void* pool);
void __dl__8igObjectFPv(void* self);
}

struct Members {
    igU8 _00[0x1C];
    igStringRef _1C;
};

extern "C" void* fn_800576FC() {
    void* obj = __nw__8igObjectFUlP12igMemoryPool(0x64, 0);
    if (obj)
        obj = fn_80057600(obj);
    void* result = *(void**)((char*)obj + lbl_802329D0->_390);
    if (obj) {
        *(void**)obj = (void*)lbl_801FA1D8;
        ((Members*)obj)->~Members();
        __dl__8igObjectFPv(obj);
    }
    return result;
}
