// Engine unit .text 0x8011B6A8..0x8011B830 (fn_8011B6A8): field setup of a class.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_twins.h"

struct Field {
    igU8 _00[0x34];
    igU8 _34;
    igU8 _35[0x38 - 0x35];
    igMetaObject* _38;
};

extern "C" {
extern igMetaObject* lbl_80232AB0;
extern igMetaObject* lbl_80232B20;
extern igMetaObject* lbl_802409E8;
extern char lbl_802198B8[];
void* fn_80056674(igMetaObject* meta, igS32 index);
igS32 fn_80056B18(igMetaObject* meta);
void fn_800566BC(igMetaObject* meta, const char* names, igS32 count);
void fn_80056738(igMetaObject* meta, const char* a, const char* b,
                 const char* c, igS32 first);
void* fn_800575B0(void* context);
void fn_80045A94(void* field, igS32 value);
}

static inline igMetaObject* cachedMeta(igMetaObject*& slot) {
    if (slot == 0)
        slot = (igMetaObject*)fn_800575B0(lbl_802329D0->_34);
    return slot;
}

#define META_FIELD(i, slot)                       \
    f = (Field*)fn_80056674(meta, n + (i));       \
    cachedMeta(slot);                             \
    f->_38 = slot;                                \
    f->_34 = 1

extern "C" void fn_8011B6A8() {
    igMetaObject* meta = lbl_802409E8;
    char* base = lbl_802198B8;
    igS32 n = fn_80056B18(meta);
    Field* f;
    fn_800566BC(meta, base + 0x20, 6);
    META_FIELD(1, lbl_80232B20);
    META_FIELD(2, lbl_80232AB0);
    META_FIELD(3, lbl_80232AB0);
    fn_80045A94(fn_80056674(meta, n + 4), -1);
    fn_80056738(meta, base + 0x80, base + 0x98, base + 0xB0, n);
}
