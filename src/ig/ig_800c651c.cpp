// Engine unit .text 0x800C651C..0x800C6578 (fn_800C651C, 1 function).
// Lazily creates the table at lbl_8023A9E0 from three strings of lbl_8020D048
// and returns it. Equivalent, not byte-matched.
// Flags: cflags_engine in configure.py (GC/2.7).
#include "ig/ig_twins.h"

extern "C" igU32 lbl_8023A9E0;
extern "C" char lbl_8020D048[];
extern "C" igU32 fn_80054328(void* a, void* b, void* c, igS32 n);

extern "C" igU32 fn_800C651C() {
    igU8* t = (igU8*)lbl_8020D048;
    if (lbl_8023A9E0 == 0)
        lbl_8023A9E0 = fn_80054328(t + 0x29C, t + 0x1EC, t + 0x244, 0x16);
    return lbl_8023A9E0;
}
