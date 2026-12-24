// Engine unit .text 0x800DE558-0x800DE70C (fn_800DE558, fn_800DE624, fn_800DE698).
// fn_800DE558 registers four slot entries of the meta object lbl_8023ADA8 and
// fixes a callback at +0x3C of that object (same shape as fn_8009E3D8).
// fn_800DE624 / fn_800DE698 are leaf nibble-wise max / min merges of two packed
// words, written to *out (no calls).
#include "ig/ig_object.h"

extern "C" {
extern void* lbl_8023ADA8;
extern void* lbl_802335B4;
extern char lbl_80211CB8[];
igS32 fn_80056B18(void* meta);
void fn_800566BC(void* meta, void* table, igS32 count);
void* fn_80056674(void* meta, igS32 index);
void fn_80056738(void* object, void* a, void* b, void* c, void* value);
void fn_80053D98(void);
void fn_800C2AFC(void);
}

extern "C" void fn_800DE558() {
    void* g = lbl_8023ADA8;
    igS32 n = fn_80056B18(g);
    fn_800566BC(g, lbl_80211CB8 + 0x10, 4);
    void* o = fn_80056674(g, n);
    if (lbl_802335B4 == 0)
        fn_80053D98();
    *(void**)((char*)o + 0x3C) = lbl_802335B4;
    *(igU8*)((char*)o + 0x28) = 0;
    fn_80056738(g, lbl_80211CB8 + 0x48, lbl_80211CB8 + 0x58, lbl_80211CB8 + 0x68, (void*)n);
    *(void**)((char*)g + 0x3C) = (void*)fn_800C2AFC;
}

// Nibble-wise merge: each 4-bit field at bits 4, 8 and 16 takes the max (or min)
// of the two inputs; the other bits are the OR (or AND) of the inputs.
static igU32 nibbleMerge(igU32 a, igU32 b, igU32 bits, bool wantMax) {
    igU32 v = bits & ~0x000F0FF0u;
    for (int sh = 4; sh <= 16; sh += 4) {
        if (sh == 12)
            continue;
        igU32 x = (a >> sh) & 0xF;
        igU32 y = (b >> sh) & 0xF;
        igU32 m = wantMax ? (x > y ? x : y) : (x < y ? x : y);
        v |= m << sh;
    }
    return v;
}

extern "C" void fn_800DE624(igU32* out, const igU32* pa, const igU32* pb) {
    igU32 a = *pa, b = *pb;
    *out = nibbleMerge(a, b, a | b, true);
}

extern "C" void fn_800DE698(igU32* out, const igU32* pa, const igU32* pb) {
    igU32 a = *pa, b = *pb;
    *out = nibbleMerge(a, b, a & b, false);
}
