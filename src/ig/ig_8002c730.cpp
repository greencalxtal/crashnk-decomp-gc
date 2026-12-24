// Engine unit .text 0x8002C730..0x8002C7BC: meta field init with one flag set (fn_8002C730).
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_types.h"

extern "C" {
igS32 fn_80056B18(void* meta);
void fn_800566BC(void* meta, const char* name, igS32 n);
void* fn_80056674(void* meta, igS32 index);
void fn_80045A94(void* field, igS32 value);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, igS32 idx);
extern void* lbl_80232BF0;
extern char lbl_801F3600[];
}

#pragma opt_propagation off
extern "C" void fn_8002C730() {
    void* meta = lbl_80232BF0;
    char* base = lbl_801F3600;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x20, 1);
    fn_80045A94(fn_80056674(meta, n), 1);
    fn_80056738(meta, base + 0x2C, base + 0x30, base + 0x34, n);
}
