// ig unit .text 0x80039094-0x80039148: meta field setup for a 3-entry table.
#include "ig/ig_object.h"

extern "C" {
igS32 fn_80056B18(void* meta);
void fn_800566BC(void* meta, const char* name, igS32 n);
void* fn_80056674(void* meta, igS32 index);
void fn_80069550(void* field, const char* name);
void fn_80045A94(void* field, igS32 value);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, igS32 idx);
extern void* lbl_80232F80;
extern char lbl_801F5B80[];
}

extern "C" void fn_80039094(void) {
    void* meta = lbl_80232F80;
    char* base = lbl_801F5B80;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x14, 3);
    fn_80069550(fn_80056674(meta, n), 0);
    fn_80045A94(fn_80056674(meta, n + 1), -1);
    fn_80069550(fn_80056674(meta, n + 2), 0);
    fn_80056738(meta, base + 0x44, base + 0x50, base + 0x5C, n);
}
