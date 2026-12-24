// ig unit .text 0x80039BB4-0x80039C10: lazily build the cached object for table lbl_801F5E10.
#include "ig/ig_object.h"

extern "C" {
void* fn_80054328(void* a, void* b, void* c, igS32 n);
extern char lbl_801F5E10[];
extern void* lbl_80232FC0;
}

extern "C" void* fn_80039BB4(void) {
    char* tbl = lbl_801F5E10;
    if (lbl_80232FC0 == 0)
        lbl_80232FC0 = fn_80054328(tbl + 0xC0, tbl + 0x78, tbl + 0x9C, 9);
    return lbl_80232FC0;
}
