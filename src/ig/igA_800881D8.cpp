// Engine unit .text 0x800881D8..0x80088270: attribute registration with two
// fields, one of them a typed array, and a callback (1 function).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
extern igMetaObject* lbl_802392B8;
extern char lbl_801FECC0[];

igS32 fn_80056B18(igMetaObject* meta);
void fn_800566BC(igMetaObject* meta, const char* name, igS32 count);
void* fn_80056674(igMetaObject* meta, igS32 index);
void fn_80056738(igMetaObject* meta, const char* a, const char* b,
                 const char* c, igS32 n);
void fn_80066930(void* field, igS32 value);
}

struct Field {
    igU8 _00[0x26];
    igU8 flag;      // 0x26
};

extern "C" void fn_800881D8() {
    igMetaObject* meta = lbl_802392B8;
    char* const base = lbl_801FECC0;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 8, 2);

    Field* field = (Field*)fn_80056674(meta, n + 1);
    fn_80066930(field, -1);
    field->flag = 0;

    fn_80056738(meta, base + 0x34, base + 0x3C, base + 0x44, n);
}
