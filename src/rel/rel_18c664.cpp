// REL unit .text 0x18C664..0x18C7B8: getMetaObject of a class registered in the
// 49DC8 pool (parent fn_80058D54, create fn_1_18C580, init fn_1_18C80C).
#include "ig/ig_twins.h"

extern "C" char lbl_1_bss_49DC8[];
extern "C" char lbl_1_data_2082C[], lbl_1_data_20834[];
extern "C" void fn_80058D54(igMetaObject**);
extern "C" igU32 fn_1_17D784();
extern "C" igMetaObject* fn_1_18C7B8();
extern "C" void* fn_1_18C580();
extern "C" void fn_1_18C80C();

static inline void reg49DC8() {
    char* b = lbl_1_bss_49DC8;
    if (b[0x1EA] == 0) {
        b[0x1E9] = 0;
        b[0x1EA] = 1;
    }
    if (b[0x1E9] == 0) b[0x1E9] = 1;
}

extern "C" void fn_1_18C664(igMetaObject** out) {
    igMetaObject* v[2];
    reg49DC8();
    fn_80057240(&v[0], 0, (igMetaObject**)(lbl_1_bss_49DC8 + 0x330), fn_80058D54,
                fn_1_17D784, fn_1_18C7B8, lbl_1_data_20834, 0xC,
                (void*)fn_1_18C580, 0, (void*)fn_1_18C80C, 0, lbl_1_data_2082C);
    IG_META_RETURN(v, out)
}
