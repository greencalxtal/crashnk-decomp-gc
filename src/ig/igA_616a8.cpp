// Engine unit .text 0x800616A8..0x80061720: class field registration
// (1 function): two field creators and three name/slot/offset tables.
#include "ig/ig_object.h"
#include "ig/ig_meta_class.h"

extern "C" {
extern igMetaObject* lbl_80233940;
extern char lbl_801FB640[];
}

extern "C" void fn_800616A8() {
    char* base = lbl_801FB640;
    igMetaObject* meta = lbl_80233940;
    igS32 count = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x18, 2);
    fn_80056738(meta, base + 0x38, base + 0x40, base + 0x48, count);
}
