// Engine unit .text 0x8008CB30..0x8008CBBC: registers one field of a
// meta class with its string-table names and default value (1 function).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
extern igMetaObject* lbl_80239410;
extern char lbl_80200510[];
igS32 fn_80056B18(igMetaObject* meta);
void fn_800566BC(igMetaObject* meta, const char* name, igS32 count);
void* fn_80056674(igMetaObject* meta, igS32 index);
void fn_8001F2FC(void* field, igS32 n);
void fn_80056738(igMetaObject* meta, const char* a, const char* b,
                 const char* c, igS32 n);
}

extern "C" void fn_8008CB30() {
    igMetaObject* meta = lbl_80239410;
    char* const base = lbl_80200510;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x14, 1);
    void* field = fn_80056674(meta, n);
    fn_8001F2FC(field, 1);
    fn_80056738(meta, base + 0x24, base + 0x28, base + 0x2C, n);
}
