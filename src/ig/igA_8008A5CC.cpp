// Engine unit .text 0x8008A5CC..0x8008A6E0: attribute registration with six
// fields (two vector defaults, a double default and an int default) (1
// function).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
extern igMetaObject* lbl_80239358;
extern char lbl_801FF868[];
extern igF32 lbl_801E6ED8;
extern igF32 lbl_801E6EDC;
extern igF64 lbl_801E6EE0;

igS32 fn_80056B18(igMetaObject* meta);
void fn_800566BC(igMetaObject* meta, const char* name, igS32 count);
void* fn_80056674(igMetaObject* meta, igS32 index);
void fn_80056738(igMetaObject* meta, const char* a, const char* b,
                 const char* c, igS32 n);
void fn_800AEF1C(void* field, igF32* vector);
void fn_8002C934(void* field, igF64 value);
void fn_80071A18(void* field, igS32 value);
}

struct Field {
    igU8 _00[0x26];
    igU8 b26;       // 0x26
};

extern "C" void fn_8008A5CC() {
    igMetaObject* meta = lbl_80239358;
    char* const base = lbl_801FF868;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x0C, 6);

    void* field = fn_80056674(meta, n + 1);
    igF32 v1[4];
    v1[0] = lbl_801E6ED8;
    v1[1] = lbl_801E6ED8;
    v1[2] = lbl_801E6ED8;
    v1[3] = lbl_801E6EDC;
    fn_800AEF1C(field, v1);

    field = fn_80056674(meta, n + 2);
    igF32 v2[4];
    v2[0] = lbl_801E6ED8;
    v2[1] = lbl_801E6ED8;
    v2[2] = lbl_801E6ED8;
    v2[3] = lbl_801E6ED8;
    fn_800AEF1C(field, v2);

    field = fn_80056674(meta, n + 3);
    fn_8002C934(field, lbl_801E6EE0);

    field = fn_80056674(meta, n + 5);
    fn_80071A18(field, -1);
    ((Field*)field)->b26 = 0;

    fn_80056738(meta, base + 0x64, base + 0x7C, base + 0x94, n);
}
