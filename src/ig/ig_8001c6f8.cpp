// Engine unit .text 0x8001C6F8..0x8001C8DC: field setup of the
// igArenaMemoryPool class (1 function). Retail name unknown; it keeps its fn_
// symbol. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
extern igMetaObject* lbl_80232948; // igArenaMemoryPool class
extern char lbl_801F0580[];        // its field tables and names
extern const igU64 lbl_801E63D8;
extern void* lbl_80232EC0;
extern void* lbl_802339E0;
extern void* lbl_802328D8;
extern void* lbl_801EEC34;

igS32 fn_80056B18(igMetaObject* meta);
void* fn_80056674(igMetaObject* meta, igS32 index);
void fn_800566BC(igMetaObject* meta, const char* creators, int count);
void fn_80056738(igMetaObject* meta, const char* a, const char* b, const char* c, igS32 first);
void* fn_800575B0(void* registry);
void fn_800723C4(void* field, igU64 value);
void fn_80072D28(void* field, igS32 value);
void fn_80031D30(void* field, void* value); // copies the default from *value
void* fn_8001C8EC();
void* fn_8001C948();
igU32 fn_8001C8DC();
}

struct MetaField {
    igU8 _00[0x14];
    igU16 _14;
    igU8 _16[0x24 - 0x16];
    igU8 _24;
    igU8 _25;
    igU8 _26;
    igU8 _27[0x34 - 0x27];
    void* (*_34)();
    void* _38;
};

#define field(meta, index) ((MetaField*)fn_80056674(meta, index))

static inline void* lazyMeta(void*& slot) {
    if (slot == 0)
        slot = fn_800575B0(lbl_802329D0->_34);
    return slot;
}

#pragma opt_propagation off
extern "C" void fn_8001C6F8() {
    igMetaObject* meta = lbl_80232948;
    char* tables = lbl_801F0580;
    igS32 first = fn_80056B18(meta);
    fn_800566BC(meta, tables + 0x20, 0x18);

    MetaField* head = field(meta, first);
    head->_14 = 4;
    head->_24 = 3;
    head->_26 = 0;
    fn_800723C4(field(meta, first + 9), lbl_801E63D8);
    fn_80072D28(field(meta, first + 0xC), 8);
    MetaField* f = field(meta, first + 0xD);
    f->_38 = lazyMeta(lbl_80232EC0);
    f = field(meta, first + 0xF);
    f->_38 = lazyMeta(lbl_802339E0);

    f = field(meta, first + 0x11);
    void* a = lbl_802328D8;
    fn_80031D30(f, &a);
    f->_34 = fn_8001C8EC;
    f = field(meta, first + 0x12);
    void* b = lbl_801EEC34;
    fn_80031D30(f, &b);
    f->_34 = fn_8001C948;

    fn_80056738(meta, tables + 0x208, tables + 0x268, tables + 0x2C8, first);
    ((void**)lbl_80232948)[0x40 / 4] = (void*)fn_8001C8DC;
}
