// ig unit .text 0x80126AF8..0x80126BD0: fn_80126AF8, registers three engine
// attributes on the meta object of a global, the 4th field has its default
// from a lazily created global, then installs the post-registration callback
// fn_80126BF0. Reconstructed from the retail disassembly; every call's
// arguments were traced in the asm. Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"

extern "C" {
igS32 fn_80056B18(void* meta);
void fn_800566BC(void* meta, const char* name, igS32 count);
void* fn_80056674(void* meta, igS32 index);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, igS32 n);
void* fn_800575B0(void* context);
void fn_80056B24(void* callback);
void fn_80126BF0(void);
extern void* lbl_80241BD0;
extern void* lbl_80241BC8;
extern char lbl_8021B500[];
extern void* lbl_802329D0;
}

extern "C" void fn_80126AF8(void) {
    void* meta = lbl_80241BD0;
    char* const base = lbl_8021B500;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x18, 1);

    igU8* field = (igU8*)fn_80056674(meta, n);
    if (lbl_80241BC8 == 0) {
        lbl_80241BC8 = fn_800575B0(*(void**)((igU8*)lbl_802329D0 + 0x34));
    }
    *(void**)(field + 0x38) = lbl_80241BC8;
    field[0x34] = 1;

    fn_80056738(meta, base + 0x2C, base + 0x30, base + 0x34, n);
    fn_80056B24((void*)fn_80126BF0);
}
