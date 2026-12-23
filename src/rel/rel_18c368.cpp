// REL unit .text 0x18C368..0x18C4B4: getMetaObject of a class registered in the
// 49DC8 pool (parent igNamedObject, create fn_1_18C268, init fn_1_18C508, no fields).
#include "ig/ig_twins.h"

extern "C" char lbl_1_bss_49DC8[];
extern "C" char lbl_1_data_207F0[];
extern "C" void igNamedObject_getMetaObject(igMetaObject**);
extern "C" igU32 fn_1_18B15C();
extern "C" igMetaObject* fn_1_18C4B4();
extern "C" void* fn_1_18C268();
extern "C" void fn_1_18C508();

static inline void reg49DC8() {
    char* b = lbl_1_bss_49DC8;
    if (b[0x1EA] == 0) {
        b[0x1E9] = 0;
        b[0x1EA] = 1;
    }
    if (b[0x1E9] == 0) b[0x1E9] = 1;
}

extern "C" void fn_1_18C368(igMetaObject** out) {
    igMetaObject* v[2];
    reg49DC8();
    fn_80057240(&v[0], 0, (igMetaObject**)(lbl_1_bss_49DC8 + 0x31C), igNamedObject_getMetaObject,
                fn_1_18B15C, fn_1_18C4B4, lbl_1_data_207F0, 0x34,
                (void*)fn_1_18C268, 0, (void*)fn_1_18C508, 0, 0);
    IG_META_RETURN(v, out)
}
