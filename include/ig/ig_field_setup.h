#ifndef IG_FIELD_SETUP_H
#define IG_FIELD_SETUP_H
/* Members and calls used by the field setup functions of the classes
 * (the init argument of fn_80057240). */
#include "ig/ig_meta_object.h"

struct FieldDesc {
    igU8 _00[0x26];
    igU8 _26;
    igU8 _27[0x34 - 0x27];
    igU8 _34;
    igU8 _35[3];
    void* _38;
};

extern "C" {
igS32 fn_80056B18(void* meta);
void fn_800566BC(void* meta, const char* name, igS32 n);
FieldDesc* fn_80056674(void* meta, igS32 index);
void* fn_800575B0(void* p);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, igS32 idx);
}

/* Class meta slot resolved on first use. */
static inline void* lazyMeta(void*& slot) {
    if (slot == 0)
        slot = fn_800575B0(lbl_802329D0->_34);
    return slot;
}
#endif
