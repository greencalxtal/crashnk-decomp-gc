// Engine unit .text 0x80057DA0..0x80057ECC: creates an igNamedObject-derived
// instance, registers it in the context slot and destroys the temporary
// through its members (1 function).
#include "ig/ig_object.h"

extern "C" {
extern char __vt__13igNamedObject[];
extern char lbl_801F7788[];
extern char lbl_801FA528[];
void* __nw__8igObjectFUlP12igMemoryPool(igU32 size, void* pool);
void __ct__8igObjectFv(void* self);
void __dl__8igObjectFPv(void* self);
}

struct Members {
    igU8 _00[8];
    igStringRef _08;
    igU8 _0C[8];
    igRef<igObject> _14;
};

extern "C" void* fn_80057DA0() {
    void* obj = __nw__8igObjectFUlP12igMemoryPool(0x18, 0);
    if (obj) {
        __ct__8igObjectFv(obj);
        *(void**)obj = (void*)__vt__13igNamedObject;
        *(void**)((char*)obj + 8) = 0;
        *(void**)obj = (void*)lbl_801F7788;
        *(void**)obj = (void*)lbl_801FA528;
        *(void**)((char*)obj + 0x14) = 0;
    }
    void* result = *(void**)((char*)obj + lbl_802329D0->_390);
    if (obj) {
        *(void**)obj = (void*)lbl_801FA528;
        ((Members*)obj)->_14.~igRef<igObject>();
        *(void**)obj = (void*)lbl_801F7788;
        *(void**)obj = (void*)__vt__13igNamedObject;
        ((Members*)obj)->_08.~igStringRef();
        __dl__8igObjectFPv(obj);
    }
    return result;
}
