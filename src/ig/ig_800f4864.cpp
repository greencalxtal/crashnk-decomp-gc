// Engine unit .text 0x800F4864..0x800F4978 (3 functions): lazy enum getters of fn_800F4620's fields.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_meta_class.h"

extern "C" {
igU32 fn_80054328(void* a, void* b, void* c, int n);
}

extern "C" igU32 lbl_8023EB98;
extern "C" char lbl_80215060[];

extern "C" igU32 fn_800F4864() {
    char* data = lbl_80215060;
    if (lbl_8023EB98 == 0)
        lbl_8023EB98 = fn_80054328(data + 0x34, data + 0x1C, data + 0x28, 3);
    return lbl_8023EB98;
}

extern "C" igU32 lbl_8023EBA0;
extern "C" char lbl_802150A0[];

extern "C" igU32 fn_800F48C0() {
    char* data = lbl_802150A0;
    if (lbl_8023EBA0 == 0)
        lbl_8023EBA0 = fn_80054328(data + 0x78, data + 0x48, data + 0x60, 6);
    return lbl_8023EBA0;
}

extern "C" igU32 lbl_8023EBA8;
extern "C" char lbl_80215128[];

extern "C" igU32 fn_800F491C() {
    char* data = lbl_80215128;
    if (lbl_8023EBA8 == 0)
        lbl_8023EBA8 = fn_80054328(data + 0x5C, data + 0x3C, data + 0x4C, 4);
    return lbl_8023EBA8;
}
