// ig unit .text 0x800212D8-0x80021364
// Retail names unknown; functions keep their fn_ symbols.

#include "ig/ig_types.h"

extern "C" {
igS32 fn_80056B18(void* meta);
void fn_800566BC(void* meta, const char* name, igS32 n);
void* fn_80056674(void* meta, igS32 index);
void fn_80045A94(void* field, igS32 value);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, igS32 idx);
extern void* lbl_80232A30;
extern char lbl_801F13A8[];
}

#pragma opt_propagation off
extern "C" void fn_800212D8() {
    void* meta = lbl_80232A30;
    char* base = lbl_801F13A8;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x20, 1);
    fn_80045A94(fn_80056674(meta, n), 1);
    fn_80056738(meta, base + 0x2C, base + 0x30, base + 0x34, n);
}
