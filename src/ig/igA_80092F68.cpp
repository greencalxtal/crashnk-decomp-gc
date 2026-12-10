// Engine unit .text 0x80092F68..0x800930C0: registers six fields of a meta
// class, four of them with a default vector through fn_800AEF1C
// (1 function).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
extern igMetaObject* lbl_80239550;
extern char lbl_80201AD0[];
extern igF32 lbl_801E6F40;
extern igF32 lbl_801E6F44;
igS32 fn_80056B18(igMetaObject* meta);
void fn_800566BC(igMetaObject* meta, const char* name, igS32 count);
void* fn_80056674(igMetaObject* meta, igS32 index);
void fn_80056738(igMetaObject* meta, const char* a, const char* b,
                 const char* c, igS32 n);
void fn_800AEF1C(void* field, igF32* m, igF32* a, igF32* b);
}

extern "C" void fn_80092F68() {
    igMetaObject* meta = lbl_80239550;
    char* const base = lbl_80201AD0;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x10, 6);
    for (igS32 i = 1; i <= 4; i++) {
        void* field = fn_80056674(meta, n + i);
        igF32 m[4] = { lbl_801E6F40, lbl_801E6F40, lbl_801E6F40, lbl_801E6F44 };
        fn_800AEF1C(field, m, &lbl_801E6F44, &lbl_801E6F40);
    }
    fn_80056738(meta, base + 0x6C, base + 0x84, base + 0x9C, n);
}
