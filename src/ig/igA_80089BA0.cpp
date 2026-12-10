// Engine unit .text 0x80089BA0..0x80089CA0: attribute registration with four
// fields, two of them backed by lazily created default objects (1 function).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
extern igMetaObject* lbl_80239330;
extern char lbl_801FF4E8[];
extern void* lbl_80239A84;
extern void* lbl_80233D34;

igS32 fn_80056B18(igMetaObject* meta);
void fn_800566BC(igMetaObject* meta, const char* name, igS32 count);
void* fn_80056674(igMetaObject* meta, igS32 index);
void fn_80056738(igMetaObject* meta, const char* a, const char* b,
                 const char* c, igS32 n);
void fn_800A978C();
void fn_80071C74();
}

struct Field {
    igU8 _00[0x35];
    igU8 b35;       // 0x35
    igU8 _36[0x3C - 0x36];
    void* p3C;      // 0x3C
    igU8 b40;       // 0x40
    igU8 b41;       // 0x41
};

extern "C" void fn_80089BA0() {
    igMetaObject* meta = lbl_80239330;
    char* const base = lbl_801FF4E8;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x1C, 4);

    Field* field = (Field*)fn_80056674(meta, n);
    if (!lbl_80239A84)
        fn_800A978C();
    field->p3C = lbl_80239A84;
    field->b35 = 1;
    field->b40 = 1;
    field->b41 = 1;

    field = (Field*)fn_80056674(meta, n + 1);
    if (!lbl_80233D34)
        fn_80071C74();
    field->p3C = lbl_80233D34;
    field->b35 = 1;
    field->b40 = 1;
    field->b41 = 1;

    fn_80056738(meta, base + 0x6C, base + 0x7C, base + 0x8C, n);
}
