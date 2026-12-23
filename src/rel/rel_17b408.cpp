// REL unit .text 0x17B408..0x17B55C: vvSplineObj meta object accessor, parent igNode.
// Builds the class meta object through fn_80057240 and hands back a counted
// handle in *out (see meta_getter.h for the refcount helpers).
//
// EQUIVALENT, not matching: same calls, arguments and refcount sequence as the
// retail disassembly; register allocation differs.
#include "rel/meta_getter.h"

extern "C" {
extern u8 lbl_1_bss_49188[];
extern char lbl_1_data_1E418[];
extern char lbl_1_data_1E420[];
void igNode_getMetaObject(void* out);
void fn_1_17B248();
void fn_1_17B5B0();
void fn_1_17B55C();
void fn_1_17B5C0();
}

extern "C" void vvSplineObj_getMetaObject(void** out) {
    u8* g = lbl_1_bss_49188;
    metaOnce(g + 0x105);
    void* sret;
    fn_80057240(&sret, 0, g + 0x114, (void*)igNode_getMetaObject, (void*)fn_1_17B5B0,
                (void*)fn_1_17B55C, lbl_1_data_1E420, 0x20, (void*)fn_1_17B248, 0, (void*)fn_1_17B5C0,
                0, lbl_1_data_1E418);
    metaStore(out, sret);
}
