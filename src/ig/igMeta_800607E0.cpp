// Engine unit .text 0x800607E0..0x8006086C: field initialiser of a class.
#include "ig/ig_meta_class.h"

extern "C" igMetaObject* lbl_80233920;
extern "C" char lbl_801FB2D8[];
extern "C" void fn_80045A94(void*, igS32);

extern "C" void fn_800607E0() {
    igMetaObject* meta = lbl_80233920;
    char* base = lbl_801FB2D8;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x20, 1);
    fn_80045A94(fn_80056674(meta, n), 1);
    fn_80056738(meta, base + 0x2C, base + 0x30, base + 0x34, n);
}
