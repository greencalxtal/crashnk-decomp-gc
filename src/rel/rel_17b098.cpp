// REL unit .text 0x17B098..0x17B1E4: vvSplineObjList meta object accessor, parent igObjectList.
// Builds the class meta object through fn_80057240 and hands back a counted
// handle in *out (see meta_getter.h for the refcount helpers).
//
// EQUIVALENT, not matching: same calls, arguments and refcount sequence as the
// retail disassembly; register allocation differs.
#include "rel/meta_getter.h"

extern "C" {
extern u8 lbl_1_bss_49188[];
extern char lbl_1_data_1E400[];
extern char lbl_1_data_1E408[];
void igObjectList_getMetaObject(void* out);
void fn_1_17AFD8();
void fn_1_17B238();
void fn_1_17B1E4();
}

extern "C" void vvSplineObjList_getMetaObject(void** out) {
    u8* g = lbl_1_bss_49188;
    metaOnce(g + 0x105);
    void* sret;
    fn_80057240(&sret, 0, g + 0x110, (void*)igObjectList_getMetaObject, (void*)fn_1_17B238,
                (void*)fn_1_17B1E4, lbl_1_data_1E408, 0x14, (void*)fn_1_17AFD8, 0, 0, 0,
                lbl_1_data_1E400);
    metaStore(out, sret);
}
