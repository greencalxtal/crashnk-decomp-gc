// ig unit .text 0x800D67D4-0x800D6B90: field setup of igPointSpriteExt's class
// (lbl_8023AC60), two lazy meta enum getters and a pool call helper.
#include "ig/ig_twins.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))

struct igPool {
    virtual void v8();
    virtual void vC();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3C();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4C();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5C();
    virtual void v60();
    virtual void v64();
    virtual void v68();
    virtual void v6C();
    virtual void v70();
    virtual void v74();
    virtual void v78();
    virtual void v7C();
    virtual void v80();
    virtual void v84();
    virtual void v88();
    virtual void v8C();
    virtual void v90();
    virtual void v94();
    virtual void v98();
    virtual void v9C();
    virtual void vA0();
    virtual void vA4();
    virtual void vA8();
    virtual void vAC();
    virtual void vB0();
    virtual void vB4();
    virtual void vB8();
    virtual void vBC();
    virtual void vC0();
    virtual void* mC4(void* data, igU32 size);
};

extern "C" igMetaObject* lbl_8023AC60;
extern "C" char lbl_80210A20[];
extern "C" char lbl_80210D08[];
extern "C" char lbl_80210D80[];
extern "C" void* lbl_8023B010;
extern "C" void* lbl_8023ADA8;
extern "C" void* lbl_8023ACB0;
extern "C" void* lbl_8023ACB8;
extern "C" void* lbl_80233D34; /* memory pool */
extern "C" const igF32 lbl_801E7448;
extern "C" igS32 fn_80056B18(igMetaObject* meta);
extern "C" void fn_800566BC(igMetaObject* meta, const char* name, igS32 count);
extern "C" void* fn_80056674(igMetaObject* meta, igS32 index);
extern "C" void fn_80056738(igMetaObject* meta, void* a, void* b, void* c, igS32 index);
extern "C" void* fn_800575B0(void* p);
extern "C" void fn_8003A1D4(void* field, igF32 value);
extern "C" void fn_80031D30(void* field, const char* name);
extern "C" void* fn_80054328(void* a, void* b, void* c, int n);
extern "C" void fn_80071C74();
extern "C" void fn_800C1EB4();
extern "C" void* fn_800D6A78();

/* Fills a global resource slot on first use from the engine globals. */
static inline void* ensureSlot(void** slot) {
    if (*slot == 0)
        *slot = fn_800575B0(*(void**)((igU8*)lbl_802329D0 + 0x34));
    return *slot;
}

extern "C" void fn_800D67D4() {
    igMetaObject* m = lbl_8023AC60;
    igS32 n = fn_80056B18(m);
    char* d = lbl_80210A20;
    fn_800566BC(m, d + 0x20, 0x12);

    void* f = fn_80056674(m, n);
    FLD(void*, f, 0x38) = ensureSlot(&lbl_8023B010);
    FLD(igU8, f, 0x3C) = 0;
    FLD(igU8, f, 0x26) = 0;

    void* g = fn_80056674(m, n + 1);
    FLD(void*, g, 0x38) = ensureSlot(&lbl_8023ADA8);
    FLD(igU8, g, 0x26) = 0;

    void* h = fn_80056674(m, n + 2);
    fn_8003A1D4(h, lbl_801E7448);
    FLD(igU8, h, 0x26) = 0;

    FLD(igU8, fn_80056674(m, n + 3), 0x26) = 0;

    void* i = fn_80056674(m, n + 4);
    fn_80031D30(i, d + 0x274);
    FLD(igU8, i, 0x26) = 0;
    FLD(void*, i, 0x34) = (void*)fn_800D6A78;

    FLD(igU8, fn_80056674(m, n + 0x5), 0x26) = 0;
    FLD(igU8, fn_80056674(m, n + 0x6), 0x26) = 0;
    FLD(igU8, fn_80056674(m, n + 0x7), 0x26) = 0;
    FLD(igU8, fn_80056674(m, n + 0x8), 0x26) = 0;
    FLD(igU8, fn_80056674(m, n + 0x9), 0x26) = 0;
    FLD(igU8, fn_80056674(m, n + 0xA), 0x26) = 0;
    FLD(igU8, fn_80056674(m, n + 0xB), 0x26) = 0;
    FLD(igU8, fn_80056674(m, n + 0xC), 0x26) = 0;
    FLD(igU8, fn_80056674(m, n + 0xD), 0x26) = 0;
    FLD(igU8, fn_80056674(m, n + 0xE), 0x26) = 0;
    FLD(igU8, fn_80056674(m, n + 0xF), 0x26) = 0;
    FLD(igU8, fn_80056674(m, n + 0x10), 0x26) = 0;
    FLD(igU8, fn_80056674(m, n + 0x11), 0x26) = 0;

    fn_80056738(m, d + 0x19C, d + 0x1E4, d + 0x22C, n);
    FLD(void*, lbl_8023AC60, 0x3C) = (void*)fn_800C1EB4;
}

extern "C" void* fn_800D6A78() {
    char* tbl = lbl_80210D08;
    if (lbl_8023ACB0 == 0)
        lbl_8023ACB0 = fn_80054328(tbl + 0x5C, tbl + 0x4C, tbl + 0x54, 2);
    return lbl_8023ACB0;
}

extern "C" void* fn_800D6AD4() {
    char* tbl = lbl_80210D80;
    if (lbl_8023ACB8 == 0)
        lbl_8023ACB8 = fn_80054328(tbl + 0x44, tbl + 0x34, tbl + 0x3C, 2);
    return lbl_8023ACB8;
}

extern "C" void* fn_800D6B30(void* self) {
    if (lbl_80233D34 == 0)
        fn_80071C74();
    return ((igPool*)lbl_80233D34)->mC4(FLD(void*, self, 8),
                                                                     FLD(igU32, self, 0xC));
}
