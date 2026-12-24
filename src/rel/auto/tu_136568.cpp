// REL unit .text 0x136568..0x1366C8: probes the SI channel at +0x48 and, for
// the first value in the array that matches the expected state, stores it at +0x50.
#include "rel/block_heap.h"

extern "C" {
u32 SIProbe(s32 chan);
s32 fn_801968B4(u32 chan, void* p);
s32 fn_801967C0(u32 chan, void* p);
s32 fn_80197A58(u32 chan, u32* out, void* p);
s32 fn_80197BB0(u32 chan, u32* in, void* p);

// Same layout as auto/tu_136404.cpp.
struct SlotTable {
    void* slot[16];
    u32 f40;
    void* sink;
    u32 chan;   // 0x48
    u8 f4C;     // 0x4C: state byte driven by the fn_8019xxxx calls
    u8 pad4D[3];
    u32 f50;    // 0x50: result
    u32 f54;
};

s32 fn_1_136568(void* self, u32 a, u32* vals, s32 count) {
    SlotTable* t = (SlotTable*)self;
    for (s32 i = 0; i < count; i++) {
        u32 v = vals[i];
        if (SIProbe(t->chan) != 0x40000) continue;
        if (fn_801968B4(t->chan, &t->f4C) != 0) continue;
        u32 got = 0;
        if (fn_801967C0(t->chan, &t->f4C) != 0 || t->f4C != 0x28) continue;
        if (fn_80197A58(t->chan, &got, &t->f4C) != 0 || got != v) continue;
        u32 tmp = a;
        if (fn_801967C0(t->chan, &t->f4C) != 0 || t->f4C != 0x20) continue;
        if (fn_80197BB0(t->chan, &tmp, &t->f4C) != 0) continue;
        if (fn_801967C0(t->chan, &t->f4C) != 0 || t->f4C != 0x30) continue;
        t->f50 = v;
        return 1;
    }
    return 0;
}
}
