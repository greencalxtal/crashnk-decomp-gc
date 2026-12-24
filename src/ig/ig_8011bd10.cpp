// Engine unit .text 0x8011BD10..0x8011BE8C (fn_8011BD10): field setup of a class.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_twins.h"

struct Field {
    igU8 _00[0x34];
    union {
        igU8 _34;
        void* _34fn;
    };
    igMetaObject* _38;
};

extern "C" {
extern igMetaObject* lbl_80232B20;
extern igMetaObject* lbl_80240A08;
extern igMetaObject* lbl_80240A10;
extern char lbl_80219AA0[];
void* fn_80056674(igMetaObject* meta, igS32 index);
igS32 fn_80056B18(igMetaObject* meta);
void fn_800566BC(igMetaObject* meta, const char* names, igS32 count);
void fn_80056738(igMetaObject* meta, const char* a, const char* b,
                 const char* c, igS32 first);
void* fn_800575B0(void* context);
void fn_80045A94(void* field, igS32 value);
void fn_80031D30(void* field, const char* name);
void* fn_8011BE9C();
void* fn_8011BEF8();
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

extern "C" void fn_8011BD10() {
    igMetaObject* meta = lbl_80240A10;
    char* base = lbl_80219AA0;
    igS32 n = fn_80056B18(meta);
    Field* f;
    fn_800566BC(meta, base + 0x1C, 0xB);
    f = (Field*)fn_80056674(meta, n);
    fn_80031D30(f, base + 0x16C);
    f->_34fn = (void*)fn_8011BE9C;
    f = (Field*)fn_80056674(meta, n + 1);
    fn_80031D30(f, base + 0x170);
    f->_34fn = (void*)fn_8011BEF8;
    META_FIELD(3, lbl_80240A08);
    fn_80045A94(fn_80056674(meta, n + 4), -1);
    META_FIELD(5, lbl_80232B20);
    fn_80056738(meta, base + 0xE8, base + 0x114, base + 0x140, n);
}
