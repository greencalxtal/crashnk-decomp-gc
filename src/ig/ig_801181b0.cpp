// ig unit .text 0x801181B0-0x8011823C
// Field registration of one class (one integer field).

#include "ig/ig_object.h"

extern "C" {
igS32 fn_80056B18(igMetaObject* meta);
void fn_800566BC(igMetaObject* meta, const char* name, igS32 count);
void* fn_80056674(igMetaObject* meta, igS32 index);
void fn_80056738(igMetaObject* meta, const char* a, const char* b,
                 const char* c, igS32 n);
void* fn_800575B0(void* pool);
}

/* A registered meta field: only the bytes this unit writes. */
struct Field {
    igU8 _00[0x26];
    igU8 _26;
    igU8 _27[0x34 - 0x27];
    void* _34; /* a function, or a flag byte for reference fields */
    void* _38; /* meta object of a reference field */
};

/* Meta object of the referenced class, looked up on first use. */
static inline void* cached(void*& slot) {
    if (slot == 0)
        slot = fn_800575B0(lbl_802329D0->_34);
    return slot;
}

extern "C" {
extern igMetaObject* lbl_80240970;
extern char lbl_80219288[];
void fn_80045A94(void* field, igS32 value);
}

extern "C" void fn_801181B0() {
    igMetaObject* meta = lbl_80240970;
    char* desc = lbl_80219288;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, desc + 0x1C, 1);
    fn_80045A94(fn_80056674(meta, n), -1);
    fn_80056738(meta, desc + 0x30, desc + 0x34, desc + 0x38, n);
}
