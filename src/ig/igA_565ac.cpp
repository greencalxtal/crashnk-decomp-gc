// Engine unit .text 0x800565AC..0x8005695C: the meta field list helpers.
// fn_800565AC / fn_800565F4 register a field, fn_80056674 returns one, and
// fn_80056688 finds one by name. fn_800566BC registers the creators of a
// range, fn_80056738 lays out the named field tables and fn_800567D0 assigns
// the instance offsets of every field once the list is complete.
#include "ig/ig_meta_class.h"
#include "ig/ig_vtable.h"

extern "C" {
extern igContext* lbl_802329D0;
extern void* lbl_80233600;

void fn_80056588(igMetaObject* meta, igMetaField* field);
void fn_80054E54(void* meta);
void fn_80054B30(igMetaField* field, void* name, void* slot, void* offsets,
                 igMetaObject* meta);
void fn_80045F98(igMetaList* list, igS32 count);
igU32 fn_8004B34C(void* p);
igMetaField* fn_8004606C(igMetaList* list, void* table, const char* name);
void fn_8001E968(igContext* context, igMetaObject* meta);
}

// The field members read or written here.
struct FieldEx {
    igU8 _00[8];
    igS32 _08;       // instance offset
    igU8 _0C[0x12 - 0x0C];
    igU16 _12;       // slot index
    igU16 _14;       // size
    igU8 _16[0x18 - 0x16];
    void* _18;       // owning meta object
    igU8 _1C[0x24 - 0x1C];
    igU32 _24;
    igU8 _25;        // ready flag
};

// The meta object members beyond the header fields.
struct MetaEx {
    igU8 _00[0x20];
    igU32 _20;
    igU32 _24;       // flags (same word as igMetaObject::_flags)
    igMetaList* _28;
    igU8 _2C[0x38 - 0x2C];
    igMetaObject* _38; // parent
    igU8 _3C[0x48 - 0x3C];
    igS32 _48;
    igU8 _4C[0x5C - 0x4C];
    igU16 _5C;
};

extern "C" void fn_800565AC(igMetaObject* meta, igMetaField* field) {
    fn_80054E54(field);
    fn_80056588(meta, field);
}

extern "C" void fn_800565F4(igMetaObject* meta, igS32 index, igMetaField* field) {
    fn_80054E54(field);
    igMetaList* list = meta->_fields;
    igS32 count = list->_data ? (igS32)(fn_8004B34C(list->_data) >> 2) : 0;
    if (index >= count)
        fn_80045F98(list, index);
    list->_data[index] = field;
}

extern "C" igMetaField* fn_80056674(igMetaObject* meta, igS32 index) {
    return (igMetaField*)meta->_fields->_data[index];
}

extern "C" igMetaField* fn_80056688(igMetaObject* meta, const char* name) {
    return fn_8004606C(meta->_fields, lbl_80233600, name);
}

extern "C" void fn_800566BC(igMetaObject* meta, void* creators, igS32 count) {
    for (igS32 i = 0; i < count; i++) {
        void* field =
            ((void* (*)(void*))((void**)creators)[i])(lbl_802329D0->_34);
        fn_80056588(meta, (igMetaField*)field);
    }
}

extern "C" void fn_80056738(igMetaObject* meta, void* names, void* slots,
                            void* offsets, igS32 first) {
    igS32 n = fn_80056B18(meta);
    igS32 index = first;
    igS32 table = 0;
    igS32 listOff = first * 4;
    while (index < n) {
        igMetaField* field = (igMetaField*)meta->_fields->_data[listOff / 4];
        fn_80054B30(field, ((void**)names)[table], ((void**)slots)[table],
                    ((void**)offsets)[table], meta);
        fn_80054E54(field);
        index++;
        listOff += 4;
        table++;
    }
}

extern "C" void fn_800567D0(igMetaObject* meta) {
    MetaEx* m = (MetaEx*)meta;
    igS32 n = fn_80056B18(meta);
    igS32 base = 0;
    igS32 count = 0;
    igS32 i = 0;
    igU32 maxSize = 4;
    igS32 maxSize2 = 4;
    igS32 maxEnd = 0;

    while (i < n) {
        FieldEx* field = (FieldEx*)fn_80056674(meta, i);
        igU32 size = (igU32)((igObjectVt0*)field)->v0x060() & 0xFFFF;
        if (size > (maxSize & 0xFFFF))
            maxSize = size;
        if (field->_25) {
            count++;
            // Grows downwards: the field goes below the previous one,
            // aligned down to its own size.
            igS32 v = (igS32)((base - field->_14) & ~(size - 1));
            field->_08 = v;
            base = v;
        } else {
            igS32 isNew;
            igMetaObject* parent = m->_38;
            if (!parent)
                isNew = 1;
            else if (fn_80056B18(parent) <= i)
                isNew = 1;
            else
                isNew = fn_80056674(parent, i) != (igMetaField*)field;
            if (isNew) {
                field->_12 = (igU16)(i - count);
                field->_18 = meta;
            }
            if (maxSize2 < (igS32)size)
                maxSize2 = (igS32)size;
        }
        igS32 end = field->_08 + field->_14;
        if (end > maxEnd)
            maxEnd = end;
        i++;
    }

    m->_5C = (igU16)maxSize;
    if (m->_48 != -1) {
        m->_20 = (igU32)-(base & ~(maxSize2 - 1));
    }
    m->_24 |= 4;
    fn_8001E968(lbl_802329D0, meta);
}
