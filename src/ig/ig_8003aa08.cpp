// ig unit .text 0x8003AA08-0x8003AA44: set up a meta field table and hook its 0x3C slot to fn_8003AA98.
#include "ig/ig_object.h"

extern "C" {
igS32 fn_80056B18(void* meta);
void fn_800566BC(void* meta, const char* name, igS32 n);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, igS32 idx);
void fn_8003AA98(void);
extern void* lbl_80232FE8;
extern char lbl_801F61D8[];
}

extern "C" void fn_8003AA08(void) {
    void* meta = lbl_80232FE8;
    char* base = lbl_801F61D8;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0xC, 1);
    fn_80056738(meta, base + 0x1C, base + 0x20, base + 0x24, n);
    *(void**)((char*)lbl_80232FE8 + 0x3C) = (void*)fn_8003AA98;
}
