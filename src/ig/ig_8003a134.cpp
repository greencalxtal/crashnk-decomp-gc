// ig unit .text 0x8003A134-0x8003A1D4: format a float with lbl_801F6068 and intern the text into *self.
#include "ig/ig_object.h"

extern "C" {
int sprintf(char*, const char*, ...);
igU32 fn_80046988(igS32 size);
igU32 fn_8004679C(igU32 memory);
igU32 fn_800468DC(igU32 pool, char* text);
extern char lbl_801F6068[];
extern igU32 lbl_802333A8;
}

extern "C" igU32 fn_8003A134(igU32* self, float* v) {
    char buf[0x400];
    sprintf(buf, lbl_801F6068, *v);
    if (lbl_802333A8 == 0) {
        igU32 pool = fn_80046988(0x10);
        if (pool)
            pool = fn_8004679C(pool);
        lbl_802333A8 = pool;
    }
    igU32 interned = fn_800468DC(lbl_802333A8, buf);
    *self = interned;
    return interned;
}
