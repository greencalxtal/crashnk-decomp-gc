// REL unit .text 0x17BB88..0x17BCDC: vvTransformSource meta object accessor, parent igTransformSource.
// Builds the class meta object through fn_80057240 and hands back a counted
// handle in *out (see meta_getter.h for the refcount helpers).
//
// EQUIVALENT, not matching: same calls, arguments and refcount sequence as the
// retail disassembly; register allocation differs.
#include "rel/meta_getter.h"

extern "C" {
extern u8 lbl_1_bss_492A8[];
extern char lbl_1_data_1E698[];
extern char lbl_1_data_1E6A4[];
void igTransformSource_getMetaObject(void* out);
void fn_1_17BA64();
void fn_1_17BD30();
void fn_1_17BCDC();
void fn_1_17BD40();
}

extern "C" void vvTransformSource_getMetaObject(void** out) {
    u8* g = lbl_1_bss_492A8;
    metaOnce(g + 0x435);
    void* sret;
    fn_80057240(&sret, 0, g + 0x448, (void*)igTransformSource_getMetaObject, (void*)fn_1_17BD30,
                (void*)fn_1_17BCDC, lbl_1_data_1E6A4, 0x14, (void*)fn_1_17BA64, 0, (void*)fn_1_17BD40,
                0, lbl_1_data_1E698);
    metaStore(out, sret);
}
