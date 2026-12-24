// ig unit .text 0x800446CC-0x80044D48
// Engine unit (1 function): field registration of the meta object at
// lbl_80233274, descriptor table at lbl_801F6EA8. Equivalent C.
#include "ig/ig_twins.h"

extern "C" {
extern igMetaObject* lbl_80233274;
extern char lbl_801F6EA8[];
extern void* lbl_80233854;
extern void* lbl_80232F98;
extern void* lbl_80232A44;
extern void* lbl_80232AE8;
extern void* lbl_80232AD8;
extern void* lbl_80232AF8;
extern void* lbl_802335F8;
extern void* lbl_80233500;
extern void* lbl_80233838;
void fn_800565F4(igMetaObject* meta, igS32 index, igMetaField* field);
void fn_8005DE90();
igS32 fn_80056B18(igMetaObject* meta);
void fn_800566BC(igMetaObject* meta, void* creators, igS32 count);
void* fn_80056674(igMetaObject* meta, igS32 index);
void fn_80056738(igMetaObject* meta, void* a, void* b, void* c, igS32 index);
void* fn_800575B0(void* p);
void fn_80021798();
void fn_80045A94(void* field, igS32 value);
void fn_8001F2FC(void* field, char value);
void fn_80069550(void* field, const char* name);
}

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))

static inline void* lazyPool(void*& slot) {
    if (!slot)
        slot = fn_800575B0(lbl_802329D0->_34);
    return slot;
}

static inline void* lazy44(void*& slot) {
    if (!slot)
        fn_80021798();
    return slot;
}

struct Tbl {
    char _pad_creators[0x24];
    char creators[4];
    char _pad_names[0x4EC];
    char names[4];
    char _pad_slots[0xE0];
    char slots[4];
    char _pad_offsets[0xE0];
    char offsets[4];
    char _pad_field0[0xE0];
    char field0[4];
    char _pad_field1[0x4];
    char field1[4];
    char _pad_field2[0x4];
    char field2[4];
};

extern "C" void fn_800446CC() {
    igMetaObject* meta = lbl_80233274;
    Tbl* tbl = (Tbl*)lbl_801F6EA8;
    char* setters = (char*)&lbl_80233274;
    igS32 base = fn_80056B18(meta);
    void* f;
    void* rec;
    igS32 index;

    fn_800566BC(meta, tbl->creators, 0x39);

    f = fn_80056688(meta, tbl->field0);
    index = ((igFieldArray*)meta->_fields)->indexOf(f);
    rec = fn_8005A4DC(f, 1);
    if (!lbl_80233854)
        fn_8005DE90();
    FLD(void*, rec, 0x3C) = lbl_80233854;
    FLD(void*, rec, 0x38) = 0;
    FLD(igU8, rec, 0x26) = 0;
    FLD(void*, rec, 0x1C) = setters + 4;
    fn_800565F4(meta, index, (igMetaField*)rec);

    f = fn_80056688(meta, tbl->field1);
    index = ((igFieldArray*)meta->_fields)->indexOf(f);
    rec = fn_8005A4DC(f, 1);
    FLD(igU8, rec, 0x26) = 0;
    FLD(void*, rec, 0x1C) = setters + 8;
    fn_800565F4(meta, index, (igMetaField*)rec);

    f = fn_80056688(meta, tbl->field2);
    index = ((igFieldArray*)meta->_fields)->indexOf(f);
    rec = fn_8005A4DC(f, 1);
    FLD(igU8, rec, 0x26) = 0;
    FLD(void*, rec, 0x1C) = setters + 12;
    fn_800565F4(meta, index, (igMetaField*)rec);

    fn_80045A94(fn_80056674(meta, base), 0xFADA);
    fn_80045A94(fn_80056674(meta, base + 0x1), 5);
    f = fn_80056674(meta, base + 0x2);
    FLD(void*, f, 0x38) = lazyPool(lbl_80232F98);
    FLD(igU8, f, 0x26) = 0;
    FLD(igU8, fn_80056674(meta, base + 0x10), 0x26) = 0;
    fn_80045A94(fn_80056674(meta, base + 0x11), -1);
    f = fn_80056674(meta, base + 0x13);
    FLD(void*, f, 0x3C) = lazy44(lbl_80232A44);
    f = fn_80056674(meta, base + 0x14);
    FLD(void*, f, 0x3C) = lazy44(lbl_80232A44);
    f = fn_80056674(meta, base + 0x15);
    FLD(void*, f, 0x3C) = lazy44(lbl_80232A44);
    f = fn_80056674(meta, base + 0x16);
    FLD(void*, f, 0x3C) = lazy44(lbl_80232A44);
    f = fn_80056674(meta, base + 0x17);
    FLD(void*, f, 0x38) = lazyPool(lbl_80232AE8);
    f = fn_80056674(meta, base + 0x18);
    FLD(void*, f, 0x38) = lazyPool(lbl_80232AD8);
    f = fn_80056674(meta, base + 0x1A);
    FLD(void*, f, 0x3C) = lazy44(lbl_80232A44);
    FLD(void*, fn_80056674(meta, base + 0x1B), 0x38) = lbl_802335F8;
    fn_80045A94(fn_80056674(meta, base + 0x20), -1);
    f = fn_80056674(meta, base + 0x21);
    FLD(void*, f, 0x3C) = lazy44(lbl_80232A44);
    fn_80069550(fn_80056674(meta, base + 0x23), 0);
    f = fn_80056674(meta, base + 0x24);
    FLD(void*, f, 0x3C) = lazy44(lbl_80232A44);
    f = fn_80056674(meta, base + 0x26);
    FLD(void*, f, 0x38) = lazyPool(lbl_80232AF8);
    f = fn_80056674(meta, base + 0x28);
    FLD(void*, f, 0x3C) = lazy44(lbl_80232A44);
    fn_80045A94(fn_80056674(meta, base + 0x2A), -1);
    f = fn_80056674(meta, base + 0x2B);
    FLD(void*, f, 0x3C) = lazy44(lbl_80232A44);
    fn_80045A94(fn_80056674(meta, base + 0x2E), -1);
    fn_8001F2FC(fn_80056674(meta, base + 0x32), 1);
    fn_8001F2FC(fn_80056674(meta, base + 0x33), 1);
    FLD(void*, fn_80056674(meta, base + 0x35), 0x38) = lbl_80233500;
    FLD(void*, fn_80056674(meta, base + 0x36), 0x38) = lbl_80233500;
    FLD(void*, fn_80056674(meta, base + 0x37), 0x38) = lbl_80233500;
    f = fn_80056674(meta, base + 0x38);
    FLD(void*, f, 0x38) = lazyPool(lbl_80233838);

    fn_80056738(meta, tbl->names, tbl->slots, tbl->offsets, base);
}
