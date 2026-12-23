// REL unit .text 0x18B990..0x18BAE4: getMetaObject of a class registered in the
// 49DC8 pool (parent igObjectList, create fn_1_18B8D0, init fn_1_18BB38).
// Once-guard on the pool flags, then fn_80057240 and the counted-reference tail.
#include "ig/ig_twins.h"

extern "C" char lbl_1_bss_49DC8[];
extern "C" char lbl_1_data_20794[], lbl_1_data_2079C[];
extern "C" void igObjectList_getMetaObject(igMetaObject**);
extern "C" igU32 fn_1_17B238();
extern "C" igMetaObject* fn_1_18BAE4();
extern "C" void* fn_1_18B8D0();
extern "C" void fn_1_18BB38();

static inline void reg49DC8() {
    char* b = lbl_1_bss_49DC8;
    if (b[0x1EA] == 0) {
        b[0x1E9] = 0;
        b[0x1EA] = 1;
    }
    if (b[0x1E9] == 0) b[0x1E9] = 1;
}

extern "C" void fn_1_18B990(igMetaObject** out) {
    igMetaObject* v[2];
    reg49DC8();
    fn_80057240(&v[0], 0, (igMetaObject**)(lbl_1_bss_49DC8 + 0x300), igObjectList_getMetaObject,
                fn_1_17B238, fn_1_18BAE4, lbl_1_data_2079C, 0x14,
                (void*)fn_1_18B8D0, 0, (void*)fn_1_18BB38, 0, lbl_1_data_20794);
    IG_META_RETURN(v, out)
}
