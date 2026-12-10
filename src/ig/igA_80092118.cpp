// Engine unit .text 0x80092118..0x80092210: registers three fields of a meta
// class, sharing a lazily built global (1 function).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
extern igMetaObject* lbl_80239530;
extern char lbl_80201778[];
extern igU32 lbl_802394E0;
extern igS32 lbl_802337FC;
igS32 fn_80056B18(igMetaObject* meta);
void fn_800566BC(igMetaObject* meta, const char* name, igS32 count);
void* fn_80056674(igMetaObject* meta, igS32 index);
void fn_8001F2FC(void* field, igS32 n);
void fn_80056738(igMetaObject* meta, const char* a, const char* b,
                 const char* c, igS32 n);
igU32 fn_800575B0(void* arg);
}

struct Field {
    igU8 _00[0x26];
    igU8 b26;   // 0x26
    igU8 _27[0x38 - 0x27];
    igU32 w38;  // 0x38
};

extern "C" void fn_80092118() {
    igMetaObject* meta = lbl_80239530;
    char* const base = lbl_80201778;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x1C, 3);
    Field* field = (Field*)fn_80056674(meta, n);
    if (lbl_802394E0 == 0)
        lbl_802394E0 = fn_800575B0(lbl_802329D0->_34);
    field->w38 = lbl_802394E0;
    field = (Field*)fn_80056674(meta, n + 1);
    fn_8001F2FC(field, 1);
    field = (Field*)fn_80056674(meta, n + 2);
    field->w38 = lbl_802337FC;
    field->b26 = 0;
    fn_80056738(meta, base + 0x48, base + 0x54, base + 0x60, n);
}
