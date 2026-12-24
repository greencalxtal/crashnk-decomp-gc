#ifndef IG_FIELD_SETUP_H
#define IG_FIELD_SETUP_H
/* Members and calls used by the field setup functions of the classes
 * (the init argument of fn_80057240). */
#include "ig/ig_meta_class.h"

struct FieldDesc {
    igU8 _00[0x26];
    igU8 _26;
    igU8 _27[0x34 - 0x27];
    igU8 _34;
    igU8 _35[3];
    void* _38;
};

extern "C" {
void* fn_800575B0(void* p);
}

/* fn_80056674 (ig_meta_class.h) seen through the members set here. */
static inline FieldDesc* fieldDesc(igMetaObject* meta, igS32 index) {
    return (FieldDesc*)fn_80056674(meta, index);
}

/* Class meta slot resolved on first use. */
static inline void* lazyMeta(void*& slot) {
    if (slot == 0)
        slot = fn_800575B0(lbl_802329D0->_34);
    return slot;
}
#endif
