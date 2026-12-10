// Engine unit .text 0x8008D940..0x8008D9D8: attribute registration with one
// field configured by three immediate words (1 function).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
extern igMetaObject* lbl_80239438;
extern char lbl_80200940[];

igS32 fn_80056B18(igMetaObject* meta);
void fn_800566BC(igMetaObject* meta, const char* name, igS32 count);
void* fn_80056674(igMetaObject* meta, igS32 index);
void fn_80056738(igMetaObject* meta, const char* a, const char* b,
                 const char* c, igS32 n);
void fn_800723C4(void* field, igU32 a, igU32 b, igU32 c);
}

extern "C" void fn_8008D940() {
    igMetaObject* meta = lbl_80239438;
    char* const base = lbl_80200940;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x14, 2);
    void* field = fn_80056674(meta, n + 1);
    fn_800723C4(field, 0x40710000, 0x40712635, 0x71603524);
    fn_80056738(meta, base + 0x30, base + 0x38, base + 0x40, n);
}
