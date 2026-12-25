// ig unit .text 0x80032210-0x8003229C: meta field init.
// Flags: cflags_engine in configure.py (GC/2.7).
#include "ig/ig_types.h"

extern "C" {
igS32 fn_80056B18(void* meta);
void fn_800566BC(void* meta, const char* name, igS32 n);
void* fn_80056674(void* meta, igS32 index);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, igS32 idx);
extern void* lbl_80232C80;
extern char lbl_801F49C8[];
}

#pragma opt_propagation off
extern "C" void fn_80032210() {
    char* base = lbl_801F49C8;
    void* meta = lbl_80232C80;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x18, 1);
    ((igU8*)fn_80056674(meta, n))[0x26] = 0;
    fn_80056738(meta, base + 0x34, base + 0x38, base + 0x3C, n);
}
