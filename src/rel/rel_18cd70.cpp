// REL unit .text 0x18CD70..0x18CEC4: getMetaObject of a class registered in the
// 49DC8 pool (parent fn_80058D54, create fn_1_18CC8C, init fn_1_18CF18).
#include "ig/ig_twins.h"

extern "C" char lbl_1_bss_49DC8[];
extern "C" char lbl_1_data_208DC[], lbl_1_data_208E4[];
extern "C" void fn_80058D54(igMetaObject**);
extern "C" igU32 fn_1_17D784();
extern "C" igMetaObject* fn_1_18CEC4();
extern "C" void* fn_1_18CC8C();
extern "C" void fn_1_18CF18();

static inline void reg49DC8() {
    char* b = lbl_1_bss_49DC8;
    if (b[0x1EA] == 0) {
        b[0x1E9] = 0;
        b[0x1EA] = 1;
    }
    if (b[0x1E9] == 0) b[0x1E9] = 1;
}

extern "C" void fn_1_18CD70(igMetaObject** out) {
    igMetaObject* v[2];
    reg49DC8();
    fn_80057240(&v[0], 0, (igMetaObject**)(lbl_1_bss_49DC8 + 0x344), fn_80058D54,
                fn_1_17D784, fn_1_18CEC4, lbl_1_data_208E4, 0x14,
                (void*)fn_1_18CC8C, 0, (void*)fn_1_18CF18, 0, lbl_1_data_208DC);
    IG_META_RETURN(v, out)
}
