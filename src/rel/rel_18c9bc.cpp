// REL unit .text 0x18C9BC..0x18CB10: getMetaObject of a class registered in the
// 49DC8 pool (parent fn_80058D54, create fn_1_18C8D8, init fn_1_18CB64).
#include "ig/ig_twins.h"

extern "C" char lbl_1_bss_49DC8[];
extern "C" char lbl_1_data_20858[], lbl_1_data_20860[];
extern "C" void fn_80058D54(igMetaObject**);
extern "C" igU32 fn_1_17D784();
extern "C" igMetaObject* fn_1_18CB10();
extern "C" void* fn_1_18C8D8();
extern "C" void fn_1_18CB64();

static inline void reg49DC8() {
    char* b = lbl_1_bss_49DC8;
    if (b[0x1EA] == 0) {
        b[0x1E9] = 0;
        b[0x1EA] = 1;
    }
    if (b[0x1E9] == 0) b[0x1E9] = 1;
}

extern "C" void fn_1_18C9BC(igMetaObject** out) {
    igMetaObject* v[2];
    reg49DC8();
    fn_80057240(&v[0], 0, (igMetaObject**)(lbl_1_bss_49DC8 + 0x338), fn_80058D54,
                fn_1_17D784, fn_1_18CB10, lbl_1_data_20860, 0xC,
                (void*)fn_1_18C8D8, 0, (void*)fn_1_18CB64, 0, lbl_1_data_20858);
    IG_META_RETURN(v, out)
}
