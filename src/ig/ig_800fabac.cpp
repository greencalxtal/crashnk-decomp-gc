// ig unit .text 0x800FABAC-0x800FAD98
// fn_800FABAC: pushes the state of the entry selected by lbl_80239590 into the
// object lbl_8023F1E8 (vtable slot 0x98), then sets the bit of the entry selected
// by lbl_802396C8 in the bit set at +0xB8 (same as fn_800FA234) and returns 0.

#include "ig/ig_twins.h"

extern "C" {
extern void* lbl_80239590;
extern void* lbl_802396C8;
extern void* lbl_8023F1E8;
void fn_80098398(void);
void fn_800FA0E8(void* self, igU32 n);
void fn_80111CE8(igS32 a, igS32 b, igS32 c);
}

// The entry of table `t` (+0x10 table, +0x44 index array) picked by the +8 word of `key`.
static igU8* entryFor(igU8* t, igU8* key) {
    igU8* table = *(igU8**)(t + 0x10);
    igU32* index = *(igU32**)(t + 0x44);
    return (igU8*)((void**)*(void**)(table + 0x10))[index[*(igU32*)(key + 8)]];
}

// fn_800FA234 expanded in place: append one bit (+0x08 words, +0x10 data, +0x14 bit count).
static inline void pushBit(void* set, igU8 value) {
    igU8* s = (igU8*)set;
    igU32 idx = *(igU32*)(s + 0x14);
    fn_800FA0E8(set, idx + 1);
    igU32* data = *(igU32**)(s + 0x10);
    igS32 words = *(igS32*)(s + 8);
    igS32 wi = (igS32)(idx >> 5);
    igU32 bit = 1u << (idx & 31);
    if (value) {
        igU32 v = data[wi] | bit;
        if (words != 0 && wi >= 0 && wi < words)
            data[wi] = v;
    } else {
        igU32 v = data[wi] & ~bit;
        if (words != 0 && wi >= 0 && wi < words)
            data[wi] = v;
    }
}

extern "C" igS32 fn_800FABAC(void* self, igS32 arg1) {
    igU8* t = *(igU8**)((igU8*)self + 0x34);
    igU8* e = entryFor(t, (igU8*)lbl_80239590);
    igU32 last = 0;
    if (*(igU32*)(e + 8) != 0)
        last = ((igU32*)*(void**)(e + 0x10))[*(igU32*)(e + 8) - 1];
    void* obj = lbl_8023F1E8;
    void** vt = *(void***)obj;
    ((void (*)(void*, igS32, igU32))vt[0x98 / 4])(obj, arg1, last);
    if (lbl_802396C8 == 0 || (*(igU32*)((igU8*)lbl_802396C8 + 0x24) & 4) == 0)
        fn_80098398();
    t = *(igU8**)((igU8*)self + 0x34);
    igU8* e2 = entryFor(t, (igU8*)lbl_802396C8);
    igU32 flag = 0;
    if (e2 != 0)
        flag = *(igU32*)(e2 + 8) != 0;
    pushBit(*(void**)((igU8*)lbl_8023F1E8 + 0xB8), flag);
    fn_80111CE8(arg1, 4, 1);
    return 0;
}
