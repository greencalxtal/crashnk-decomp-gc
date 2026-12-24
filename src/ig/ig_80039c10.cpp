// ig unit .text 0x80039C10-0x80039C6C: lazily build the cached object for table lbl_801F5EE0.
#include "ig/ig_object.h"

extern "C" {
void* fn_80054328(void* a, void* b, void* c, igS32 n);
extern char lbl_801F5EE0[];
extern void* lbl_80232FC8;
}

extern "C" void* fn_80039C10(void) {
    char* tbl = lbl_801F5EE0;
    if (lbl_80232FC8 == 0)
        lbl_80232FC8 = fn_80054328(tbl + 0x50, tbl + 0x38, tbl + 0x44, 3);
    return lbl_80232FC8;
}
