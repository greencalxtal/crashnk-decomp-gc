// ig unit .text 0x8006B184-0x8006B240: meta field initialiser for the first of
// two fields: the cached value lbl_80232A44 (created by fn_80021798 when
// empty) goes to +0x3C, three enable bytes at +0x35, +0x40 and +0x41.
#include "ig/ig_meta_class.h"

extern "C" {
extern igMetaObject* lbl_80233AF0;
extern char lbl_801FC6B0[];
extern void* lbl_80232A44;
void fn_80021798(void);
}

extern "C" void fn_8006B184(void) {
    char* data = lbl_801FC6B0;
    igMetaObject* meta = lbl_80233AF0;
    igS32 first = fn_80056B18(meta);
    fn_800566BC(meta, data + 0xC, 2);
    char* field = (char*)fn_80056674(meta, first);
    if (lbl_80232A44 == 0)
        fn_80021798();
    *(void**)(field + 0x3C) = lbl_80232A44;
    *(igU8*)(field + 0x35) = 1;
    *(igU8*)(field + 0x40) = 1;
    *(igU8*)(field + 0x41) = 1;
    fn_80056738(meta, data + 0x24, data + 0x2C, data + 0x34, first);
}
