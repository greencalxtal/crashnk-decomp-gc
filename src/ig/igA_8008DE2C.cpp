// Engine unit .text 0x8008DE2C..0x8008DF18: attribute registration with five
// fields (a callback, a float default and a vector default) (1 function).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
extern igMetaObject* lbl_80239458;
extern char lbl_80200A78[];
extern igF32 lbl_801E6EF0;
extern igF32 lbl_801E6EF4;
extern igF32 lbl_801E6EF8;

igS32 fn_80056B18(igMetaObject* meta);
void fn_800566BC(igMetaObject* meta, const char* name, igS32 count);
void* fn_80056674(igMetaObject* meta, igS32 index);
void fn_80056738(igMetaObject* meta, const char* a, const char* b,
                 const char* c, igS32 n);
void fn_80031D30(void* field, const char* name);
void fn_8003A1D4(void* field, igF32 value);
void fn_800AEF1C(void* field, igF32* vector);
void fn_800C82C0();
}

struct Field {
    igU8 _00[0x34];
    void* p34;      // 0x34
};

extern "C" void fn_8008DE2C() {
    igMetaObject* meta = lbl_80239458;
    char* const base = lbl_80200A78;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x0C, 5);

    Field* field = (Field*)fn_80056674(meta, n);
    fn_80031D30(field, base + 0x8C);
    field->p34 = (void*)fn_800C82C0;

    field = (Field*)fn_80056674(meta, n + 2);
    fn_8003A1D4(field, lbl_801E6EF0);

    field = (Field*)fn_80056674(meta, n + 4);
    igF32 v[4];
    v[0] = lbl_801E6EF4;
    v[1] = lbl_801E6EF4;
    v[2] = lbl_801E6EF4;
    v[3] = lbl_801E6EF8;
    fn_800AEF1C(field, v);

    fn_80056738(meta, base + 0x50, base + 0x64, base + 0x78, n);
}
