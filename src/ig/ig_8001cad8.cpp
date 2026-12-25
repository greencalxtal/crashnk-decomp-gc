// Engine unit .text 0x8001CAD8..0x8001CBF4: drops one reference of the engine
// context and shuts it down with the last one (1 function). Retail name
// unknown; it keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
void fn_8001D9E0(igContext* self);
void fn_8001DA3C(void* self);
void fn_8001E258(igContext* self);
void fn_8001EC68(void* ptr);
extern igU64 lbl_802329D8; // context reference count
}

// The context with the two strings its destructor releases.
struct OwnedContext : igContext {
    igStringRef _394;
    igStringRef _398;
    static void operator delete(void* p) { fn_8001EC68(p); }
};

extern "C" void fn_8001CAD8() {
    if (!lbl_802329D0->_00[0x15])
        fn_8001D9E0(lbl_802329D0);
    if (--lbl_802329D8 == 0) {
        fn_8001DA3C(lbl_802329D0);
        fn_8001E258(lbl_802329D0);
        delete (OwnedContext*)lbl_802329D0;
        lbl_802329D0 = 0;
    }
}
