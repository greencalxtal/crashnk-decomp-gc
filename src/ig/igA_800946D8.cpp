// Engine unit .text 0x800946D8..0x800947D4: registers seven fields of a
// meta class, one of them sharing a lazily built global (1 function).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
extern igMetaObject* lbl_802395A8;
extern char lbl_80202278[];
extern igU32 lbl_8023AC10;
igS32 fn_80056B18(igMetaObject* meta);
void fn_800566BC(igMetaObject* meta, const char* name, igS32 count);
void* fn_80056674(igMetaObject* meta, igS32 index);
void fn_80056738(igMetaObject* meta, const char* a, const char* b,
                 const char* c, igS32 n);
igU32 fn_800575B0(void* arg);
void fn_80048270(void* field, igS32 unused, igS32 a, igS32 b);
}

struct Field {
    igU8 _00[0x26];
    igU8 b26;   // 0x26
    igU8 _27[0x38 - 0x27];
    igU32 w38;  // 0x38
};

extern "C" void fn_800946D8() {
    igMetaObject* meta = lbl_802395A8;
    char* const base = lbl_80202278;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x18, 7);
    Field* field = (Field*)fn_80056674(meta, n + 1);
    if (lbl_8023AC10 == 0)
        lbl_8023AC10 = fn_800575B0(lbl_802329D0->_34);
    field->w38 = lbl_8023AC10;
    Field* field2 = (Field*)fn_80056674(meta, n + 4);
    fn_80048270(field2, 0, -1, -1);
    field2->b26 = 0;
    ((Field*)fn_80056674(meta, n + 5))->b26 = 0;
    fn_80056738(meta, base + 0x94, base + 0xB0, base + 0xCC, n);
}
