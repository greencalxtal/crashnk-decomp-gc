// Engine unit .text 0x80052CA4..0x80052D30: field initialiser of a class.
#include "ig/ig_meta_class.h"

extern "C" igMetaObject* lbl_80233508;
extern "C" char lbl_801F9B00[];
extern "C" void fn_80045A94(void*, igS32);

extern "C" void fn_80052CA4() {
    char* base = lbl_801F9B00;
    igMetaObject* meta = lbl_80233508;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x24, 1);
    fn_80045A94(fn_80056674(meta, n), 1);
    fn_80056738(meta, base + 0x30, base + 0x34, base + 0x38, n);
}
