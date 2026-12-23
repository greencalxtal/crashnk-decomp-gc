// REL unit .text 0x18BFE8..0x18C13C: getMetaObject of a class registered in the
// 49DC8 pool (parent igObjectList, create fn_1_18BF28, init fn_1_18C190).
#include "ig/ig_twins.h"

extern "C" char lbl_1_bss_49DC8[];
extern "C" char lbl_1_data_207D8[], lbl_1_data_207E0[];
extern "C" void igObjectList_getMetaObject(igMetaObject**);
extern "C" igU32 fn_1_17B238();
extern "C" igMetaObject* fn_1_18C13C();
extern "C" void* fn_1_18BF28();
extern "C" void fn_1_18C190();

static inline void reg49DC8() {
    char* b = lbl_1_bss_49DC8;
    if (b[0x1EA] == 0) {
        b[0x1E9] = 0;
        b[0x1EA] = 1;
    }
    if (b[0x1E9] == 0) b[0x1E9] = 1;
}

extern "C" void fn_1_18BFE8(igMetaObject** out) {
    igMetaObject* v[2];
    reg49DC8();
    fn_80057240(&v[0], 0, (igMetaObject**)(lbl_1_bss_49DC8 + 0x314), igObjectList_getMetaObject,
                fn_1_17B238, fn_1_18C13C, lbl_1_data_207E0, 0x14,
                (void*)fn_1_18BF28, 0, (void*)fn_1_18C190, 0, lbl_1_data_207D8);
    IG_META_RETURN(v, out)
}
