// Engine unit .text 0x80143C78..0x80143D80 (fn_80143C78, 1 function): builds a
// temporary 0x34-byte instance, reads the slot named by the engine globals (+0x390)
// and destroys the instance again.
#include "ig/ig_twins.h"

extern "C" char lbl_80221670[];
extern "C" char lbl_8021FB78[];
extern "C" char lbl_8021EEF0[];

static void ig_unref(void* p) {
    if (p) {
        igU32* rc = (igU32*)((char*)p + 4);
        *rc -= 1;
        if ((*rc & 0x7FFFFF) == 0) fn_800590E4((igObject*)p);
    }
}

extern "C" void* fn_80143C78() {
    char* obj = (char*)__nw__8igObjectFUlP12igMemoryPool(0x34, 0);
    if (obj) {
        __ct__8igObjectFv(obj);
        *(void**)obj = lbl_80221670;
        *(void**)obj = lbl_8021FB78;
        *(void**)obj = lbl_8021EEF0;
        *(igU32*)(obj + 0x2C) = 0;
        *(igU32*)(obj + 0x30) = 0;
    }
    void* result = *(void**)(obj + lbl_802329D0->_390);
    if (obj) {
        *(void**)obj = lbl_8021EEF0;
        ig_unref(*(void**)(obj + 0x30));
        ig_unref(*(void**)(obj + 0x2C));
        __dl__8igObjectFPv(obj);
    }
    return result;
}
