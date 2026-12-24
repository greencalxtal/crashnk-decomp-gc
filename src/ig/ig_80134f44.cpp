// ig unit .text 0x80134F44-0x801350E4

#include "ig/ig_twins.h"

extern "C" igS32 fn_80056B18(igMetaObject* meta);
extern "C" void fn_800566BC(igMetaObject* meta, const char* name, int count);
extern "C" char* fn_80056674(igMetaObject* meta, igS32 index);
extern "C" void* fn_800575B0(void* pool);
extern "C" void fn_80056738(igMetaObject* meta, const char* a, const char* b, const char* c, igS32 index);

struct Names {
    char s[0x200]; // string table of the class; keeps its base in a register
};

// lazily looked up meta object cached in a static slot
static inline void* cached(void*& slot) {
    if (slot == 0)
        slot = fn_800575B0(lbl_802329D0->_34);
    return slot;
}

extern "C" igMetaObject* lbl_802422C8;
extern "C" char lbl_8021D8B0[];
extern "C" void* lbl_80239810;
extern "C" void* lbl_802422C0;
extern "C" const float lbl_801E7F18;
extern "C" const float lbl_801E7F1C;
extern "C" void fn_800A9634(void* field, const float* matrix);
extern "C" void fn_80045A94(void* field, igS32 value);

extern "C" void fn_80134F44() {
    igMetaObject* meta = lbl_802422C8;
    Names* base = (Names*)lbl_8021D8B0;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base->s + 0x18, 4);
    void* field = fn_80056674(meta, n);
    float one = lbl_801E7F18;
    float zero = lbl_801E7F1C;
    float m[16];
    m[0] = one;
    m[1] = zero;
    m[2] = zero;
    m[3] = zero;
    m[4] = zero;
    m[5] = one;
    m[6] = zero;
    m[7] = zero;
    m[8] = zero;
    m[9] = zero;
    m[10] = one;
    m[11] = zero;
    m[12] = zero;
    m[13] = zero;
    m[14] = zero;
    m[15] = one;
    // retail also fills a local (one, 0, 0, 0) that nothing reads
    fn_800A9634(field, m);
    fn_80045A94(fn_80056674(meta, n + 1), 0);
    char* f = fn_80056674(meta, n + 2);
    *(void**)(f + 0x38) = cached(lbl_80239810);
    f[0x26] = 0;
    f = fn_80056674(meta, n + 3);
    *(void**)(f + 0x38) = cached(lbl_802422C0);
    fn_80056738(meta, base->s + 0x4C, base->s + 0x5C, base->s + 0x6C, n);
}
