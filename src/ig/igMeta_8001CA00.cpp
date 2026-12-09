// Engine unit .text 0x8001CA00..0x8001CAD8: one-time engine initialisation
// (1 function). Retail name unknown; it keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).
//
// A 64-bit counter at lbl_802329D8 gates the setup: the first caller (old
// value 0) builds the 0x39C-byte context, installs it at lbl_802329D0 and
// initialises the engine; every caller then passes its argument on.

#include "ig/ig_object.h"

extern "C" igU64 lbl_802329D8;
extern "C" void* fn_8001EC48(int size);
extern "C" void* fn_8001CCF4(void* p);
extern "C" void fn_8001CE00(void* p);
extern "C" void fn_8006AFF4();
extern "C" void fn_8006B328();
extern "C" void fn_80039890();
extern "C" void fn_800640A8();
extern "C" void fn_8006619C();
extern "C" void fn_8001D3FC(void* p);
extern "C" void fn_8001CC80(void* p, void* arg);

extern "C" void fn_8001CA00(void* arg) {
    if (lbl_802329D8++ == 0) {
        lbl_802339D8.value = 0;
        lbl_802339DC.value = 1;
        void* p = fn_8001EC48(0x39C);
        if (p)
            p = fn_8001CCF4(p);
        lbl_802329D0 = (igContext*)p;
        fn_8001CE00(p);
        fn_8006AFF4();
        fn_8006B328();
        fn_80039890();
        fn_800640A8();
        fn_8006619C();
        fn_8001D3FC(lbl_802329D0);
    }
    fn_8001CC80(lbl_802329D0, arg);
}
