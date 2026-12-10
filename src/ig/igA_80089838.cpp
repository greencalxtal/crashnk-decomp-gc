// Engine unit .text 0x80089838..0x80089924: attribute registration with
// three fields sharing a lazily created default object, and a two-word
// forwarder (2 functions).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
extern igMetaObject* lbl_80239320;
extern char lbl_801FF378[];
extern void* lbl_80239A84;

igS32 fn_80056B18(igMetaObject* meta);
void fn_800566BC(igMetaObject* meta, const char* name, igS32 count);
void* fn_80056674(igMetaObject* meta, igS32 index);
void fn_80056738(igMetaObject* meta, const char* a, const char* b,
                 const char* c, igS32 n);
void fn_800A978C();
void fn_800B3928(void* arg, igU32 a, igU32 b);
}

struct Field {
    igU8 _00[0x35];
    igU8 b35;       // 0x35
    igU8 _36[0x3C - 0x36];
    void* p3C;      // 0x3C
    igU8 b40;       // 0x40
    igU8 b41;       // 0x41
};

extern "C" void fn_80089838() {
    igMetaObject* meta = lbl_80239320;
    char* const base = lbl_801FF378;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x14, 3);

    Field* field = (Field*)fn_80056674(meta, n);
    if (!lbl_80239A84)
        fn_800A978C();
    field->p3C = lbl_80239A84;
    field->b35 = 1;
    field->b40 = 1;
    field->b41 = 1;

    field = (Field*)fn_80056674(meta, n + 1);
    if (!lbl_80239A84)
        fn_800A978C();
    field->p3C = lbl_80239A84;
    field->b35 = 1;
    field->b40 = 1;
    field->b41 = 1;

    fn_80056738(meta, base + 0x5C, base + 0x68, base + 0x74, n);
}

extern "C" void fn_800898F4(void* self, void* arg) {
    fn_800B3928(arg, *(igU32*)((char*)self + 0x14), *(igU32*)((char*)self + 0x0C));
}
