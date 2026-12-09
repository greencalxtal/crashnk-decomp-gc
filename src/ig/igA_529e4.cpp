// Engine unit .text 0x800529E4..0x80052AFC: creates an igObject-derived
// instance, registers it in the context slot and destroys the temporary
// through its base classes and members (1 function).
#include "ig/ig_object.h"

extern "C" {
extern char lbl_801F9A18[];
extern char lbl_801F9B50[];
extern char lbl_801FB55C[];
extern char lbl_801F9E10[];
void fn_80053B9C(void* self);
void* __nw__8igObjectFUlP12igMemoryPool(igU32 size, void* pool);
void __dl__8igObjectFPv(void* self);
}

struct Members {
    igU8 _00[0xC];
    igStringRef _0C;
    igU8 _10[0x38];
    igRef<igObject> _48;
};

extern "C" void* fn_800529E4() {
    void* obj = __nw__8igObjectFUlP12igMemoryPool(0x50, 0);
    if (obj) {
        fn_80053B9C(obj);
        *(void**)obj = (void*)lbl_801F9A18;
    }
    void* result = *(void**)((char*)obj + lbl_802329D0->_390);
    if (obj) {
        *(void**)obj = (void*)lbl_801F9A18;
        *(void**)obj = (void*)lbl_801F9B50;
        ((Members*)obj)->_48.~igRef<igObject>();
        *(void**)obj = (void*)lbl_801FB55C;
        *(void**)obj = (void*)lbl_801F9E10;
        ((Members*)obj)->_0C.~igStringRef();
        __dl__8igObjectFPv(obj);
    }
    return result;
}
