// Engine unit .text 0x8005463C..0x80054760: creates an igObject-derived
// instance, registers it in the context slot and destroys the temporary
// through its members (1 function).
#include "ig/ig_object.h"

extern "C" {
extern char lbl_801F9DB0[];
void* __nw__8igObjectFUlP12igMemoryPool(igU32 size, void* pool);
void __ct__8igObjectFv(void* self);
void __dl__8igObjectFPv(void* self);
}

struct Members {
    igU8 _00[8];
    igStringRef _08;
    igRef<igObject> _0C;
    igRef<igObject> _10;
};

extern "C" void* fn_8005463C() {
    void* obj = __nw__8igObjectFUlP12igMemoryPool(0x14, 0);
    if (obj) {
        __ct__8igObjectFv(obj);
        *(void**)obj = (void*)lbl_801F9DB0;
        *(void**)((char*)obj + 8) = 0;
        *(void**)((char*)obj + 0xC) = 0;
        *(void**)((char*)obj + 0x10) = 0;
    }
    void* result = *(void**)((char*)obj + lbl_802329D0->_390);
    if (obj) {
        *(void**)obj = (void*)lbl_801F9DB0;
        ((Members*)obj)->~Members();
        __dl__8igObjectFPv(obj);
    }
    return result;
}
