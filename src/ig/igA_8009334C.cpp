// Engine unit .text 0x8009334C..0x800933E8: registers one field of a meta
// class, attaches a handler to it and stores the string-table names
// (1 function).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
extern igMetaObject* lbl_80239570;
extern char lbl_80201C70[];
igS32 fn_80056B18(igMetaObject* meta);
void fn_800566BC(igMetaObject* meta, const char* name, igS32 count);
void* fn_80056674(igMetaObject* meta, igS32 index);
void fn_80031D30(void* field, const char* name);
void fn_80056738(igMetaObject* meta, const char* a, const char* b,
                 const char* c, igS32 n);
void fn_800C7DB8();
}

extern "C" void fn_8009334C() {
    igMetaObject* meta = lbl_80239570;
    char* const base = lbl_80201C70;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x14, 1);
    void* field = fn_80056674(meta, n);
    fn_80031D30(field, base + 0x2C);
    *(void**)((char*)field + 0x34) = (void*)fn_800C7DB8;
    fn_80056738(meta, base + 0x20, base + 0x24, base + 0x28, n);
}
