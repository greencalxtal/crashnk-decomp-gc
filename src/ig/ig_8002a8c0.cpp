// Engine unit .text 0x8002A8C0..0x8002A9C4: field setup of the directory entry class (fn_8002A8C0).
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_types.h"

extern "C" {
igS32 fn_80056B18(void* meta);
void fn_800566BC(void* meta, const char* name, int n);
void* fn_80056674(void* meta, igS32 index);
void fn_80045A94(void* field, igS32 value);
void fn_80031D30(void* field, const char* name);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, igS32 idx);
igU32 fn_8002A9D4();
void* fn_8002AA30();
extern void* lbl_80232B88;
extern char lbl_801F2FE0[];
}

#pragma opt_propagation off
extern "C" void fn_8002A8C0() {
    void* meta = lbl_80232B88;
    char* base = lbl_801F2FE0;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0xC, 4);

    char* f = (char*)fn_80056674(meta, n);
    fn_80045A94(f, -1);
    f[0x26] = 0;

    f = (char*)fn_80056674(meta, n + 1);
    fn_80031D30(f, base + 0x78);
    f[0x26] = 0;
    *(void**)(f + 0x34) = (void*)fn_8002A9D4;

    f = (char*)fn_80056674(meta, n + 2);
    fn_80031D30(f, base + 0x7C);
    f[0x26] = 0;
    *(void**)(f + 0x34) = (void*)fn_8002AA30;

    ((char*)fn_80056674(meta, n + 3))[0x26] = 0;

    fn_80056738(meta, base + 0x48, base + 0x58, base + 0x68, n);
}
