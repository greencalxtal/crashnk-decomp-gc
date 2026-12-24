// ig unit .text 0x801093B8-0x80109478
// Registers the fields of the meta object lbl_8023F8D8.
#include "ig/ig_twins.h"

extern "C" {
extern igMetaObject* lbl_8023F8D8;
extern char lbl_80217988[];
extern void* lbl_80232B28;
igS32 fn_80056B18(igMetaObject* meta);
void fn_800566BC(igMetaObject* meta, const char* name, int n);
void* fn_80056674(igMetaObject* meta, igS32 index);
void* fn_800575B0(void* pool);
void fn_80056738(igMetaObject* meta, const char* a, const char* b, const char* c, igS32 first);
}

static inline void setType(void* field) {
    if (lbl_80232B28 == 0)
        lbl_80232B28 = fn_800575B0(lbl_802329D0->_34);
    *(void**)((char*)field + 0x38) = lbl_80232B28;
}

extern "C" void fn_801093B8() {
    igMetaObject* meta = lbl_8023F8D8;
    char* data = lbl_80217988;
    igS32 first = fn_80056B18(meta);
    fn_800566BC(meta, data + 0x30, 3);

    setType(fn_80056674(meta, first));

    fn_80056738(meta, data + 0xA0, data + 0xAC, data + 0xB8, first);
}
