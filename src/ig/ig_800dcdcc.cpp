// ig unit .text 0x800DCDCC-0x800DCF68: class tests of the object at +0xC.
// fn_800DCDCC returns +0x18 when its meta matches lbl_80232AB0, else 2, 3 or
// 4 for the three other metas, else 0. fn_800DCEB0 is the same with two metas
// (+0x18 on lbl_80232AA8, 3 on lbl_802399B8, 4 on lbl_802399D0, else 0).
#include "ig/ig_object.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))

extern "C" {
extern void* lbl_80232AB0;
extern void* lbl_80239938;
extern void* lbl_80239990;
extern void* lbl_802399C8;
extern igMetaObject* lbl_80232AA8;
extern void* lbl_802399B8;
extern void* lbl_802399D0;
}

/* Meta of the object held at +0xC (virtual slot 0x4C). */
static inline void* metaOf(void* self) {
    return FLD(igObject*, self, 0xC)->getMeta();
}

extern "C" igS32 fn_800DCDCC(void* self) {
    void* m = lbl_80232AB0;
    if (m == metaOf(self))
        return FLD(igS32, self, 0x18);
    m = lbl_80239938;
    if (m == metaOf(self))
        return 2;
    m = lbl_80239990;
    if (m == metaOf(self))
        return 3;
    m = lbl_802399C8;
    return m == metaOf(self) ? 4 : 0;
}

extern "C" igS32 fn_800DCEB0(void* self) {
    igMetaObject* m = lbl_80232AA8;
    if (m == metaOf(self))
        return FLD(igS32, self, 0x18);
    m = (igMetaObject*)lbl_802399B8;
    if (m == metaOf(self))
        return 3;
    m = (igMetaObject*)lbl_802399D0;
    return m == metaOf(self) ? 4 : 0;
}
