// ig unit .text 0x80108B54-0x80108D34
// Registers the fields of the meta object lbl_8023F8A0.
#include "ig/ig_twins.h"

extern "C" {
extern igMetaObject* lbl_8023F8A0;
extern char lbl_802175C0[];
extern void* lbl_80232B28;
igS32 fn_80056B18(igMetaObject* meta);
void fn_800566BC(igMetaObject* meta, const char* name, int n);
void* fn_80056674(igMetaObject* meta, igS32 index);
void* fn_800575B0(void* pool);
void fn_80056738(igMetaObject* meta, const char* a, const char* b, const char* c, igS32 first);
void fn_800723C4(void* field, igS64 value);
void fn_80031D30(void* field, const char* name);
void fn_80045A94(void* field, igS32 value);
void fn_800710F8(void* field, igS32 value);
void fn_8001CBF4();
}

static inline void setType(void* field) {
    if (lbl_80232B28 == 0)
        lbl_80232B28 = fn_800575B0(lbl_802329D0->_34);
    *(void**)((char*)field + 0x38) = lbl_80232B28;
}

extern "C" void fn_80108B54() {
    igMetaObject* meta = lbl_8023F8A0;
    char* data = lbl_802175C0;
    igS32 first = fn_80056B18(meta);
    fn_800566BC(meta, data + 0x28, 12);

    setType(fn_80056674(meta, first));
    setType(fn_80056674(meta, first + 1));
    setType(fn_80056674(meta, first + 2));
    fn_800723C4(fn_80056674(meta, first + 7), -1);

    char* field = (char*)fn_80056674(meta, first + 8);
    fn_80031D30(field, data + 0x1E8);
    *(void**)(field + 0x34) = (void*)fn_8001CBF4;

    field = (char*)fn_80056674(meta, first + 9);
    fn_80045A94(field, 1);
    field[0x26] = 0;

    fn_800710F8(fn_80056674(meta, first + 10), 0);
    field = (char*)fn_80056674(meta, first + 11);
    *(igS32*)(field + 0x34) = 3;

    fn_80056738(meta, data + 0x158, data + 0x188, data + 0x1B8, first);
}
