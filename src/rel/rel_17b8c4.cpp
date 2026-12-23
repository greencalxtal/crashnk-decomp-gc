// REL unit .text 0x17B8C4..0x17BA10: vvTransformSourceList meta object accessor, parent igObjectList.
// Builds the class meta object through fn_80057240 and hands back a counted
// handle in *out (see meta_getter.h for the refcount helpers).
//
// EQUIVALENT, not matching: same calls, arguments and refcount sequence as the
// retail disassembly; register allocation differs.
#include "rel/meta_getter.h"

extern "C" {
extern u8 lbl_1_bss_492A8[];
extern char lbl_1_data_1E678[];
extern char lbl_1_data_1E680[];
void igObjectList_getMetaObject(void* out);
void fn_1_17B804();
void fn_1_17B238();
void fn_1_17BA10();
}

extern "C" void vvTransformSourceList_getMetaObject(void** out) {
    u8* g = lbl_1_bss_492A8;
    metaOnce(g + 0x435);
    void* sret;
    fn_80057240(&sret, 0, g + 0x444, (void*)igObjectList_getMetaObject, (void*)fn_1_17B238,
                (void*)fn_1_17BA10, lbl_1_data_1E680, 0x14, (void*)fn_1_17B804, 0, 0, 0,
                lbl_1_data_1E678);
    metaStore(out, sret);
}
